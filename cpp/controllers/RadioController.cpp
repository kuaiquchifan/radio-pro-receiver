#include "RadioController.h"
#include "ChannelModel.h"
#include <QCryptographicHash>

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QJsonArray>
#include <QMap>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QStandardPaths>
#include <algorithm>

namespace {

    QString passwordHash(
        const QString &password,
        const QString &salt,
        int iterations)
    {
        QByteArray hash =
            QByteArray::fromHex(salt.toLatin1()) + password.toUtf8();

        for (int i = 0; i < iterations; ++i) {
            hash = QCryptographicHash::hash(
                hash,
                QCryptographicHash::Sha256
            );
        }

        return QString::fromLatin1(hash.toHex());
    }

    QString createPasswordSalt()
    {
        QByteArray salt;

        for (int i = 0; i < 16; ++i) {
            salt.append(static_cast<char>(
                QRandomGenerator::global()->bounded(256)
            ));
        }

        return QString::fromLatin1(salt.toHex());
    }

}



// 构造函数，并负责初始化状态、连接模型信号和启动模拟定时器。
RadioController::RadioController(ChannelModel *model, QObject *parent)
    : QObject(parent)
    , m_model(model)
{
    // 每隔一秒执行一次 simulateTick，模拟设备运行状态。
    connect(&m_timer, &QTimer::timeout, this, &RadioController::simulateTick);

    // 连接扫描定时器的超时信号到 scanTick 槽函数。
    connect(&m_scanTimer, &QTimer::timeout,
        this, &RadioController::scanTick);

    m_scanTimer.setInterval(1200);
    
    // 添加信道后校正当前索引，并立即保存最新的信道数据。
    connect(m_model, &QAbstractItemModel::rowsInserted,
            this, [this] {
                normalizeChannelIndex();
                save();
            });

    // 删除信道后校正当前索引，并保存删除后的信道数据。
    connect(m_model, &QAbstractItemModel::rowsRemoved,
            this, [this] {
                normalizeChannelIndex();
                save();
            });

    // 信道数据被修改后，更新当前信道功率并通知 QML。
    connect(m_model, &QAbstractItemModel::dataChanged,
            this, [this] {
                updateCurrentChannelPower();
                emit channelChanged();
                save();
            });
    // 整个模型被重新加载后，重新校正当前信道索引。
    connect(m_model, &QAbstractItemModel::modelReset,
            this, [this] {
                normalizeChannelIndex();
            });
    
    // 创建数据库和表
    if (!openDatabase())
        qWarning() << "Failed to open database";

    if (!createTables())
        qWarning() << "Failed to initialize database tables";

    // 从本地 JSON 文件加载信道和控制器设置。
    load();

    // 如果加载后没有任何信道，则创建默认信道。
    if (m_model->rowCount() == 0)
        m_model->addDefaultChannels();
    
    // 确保保存的信道索引仍然有效。
    normalizeChannelIndex();
    // 将当前信道记录的功率同步到控制器。
    updateCurrentChannelPower();
    // 启动一秒定时器。
    m_timer.start(1000);
}

// 返回当前选中信道的索引。
int RadioController::channelIndex() const
{
    return m_channelIndex;
}

// 从信道模型返回当前信道名称。
QString RadioController::channelName() const
{
    return m_model->channel(m_channelIndex).name;
}
// 从信道模型返回当前信道所属分组。
QString RadioController::channelGroup() const
{
    return m_model->channel(m_channelIndex).group;
}
// 从信道模型返回当前信道频率。
double RadioController::frequency() const
{
    return m_model->channel(m_channelIndex).frequency;
}
// 返回当前音量。
int RadioController::volume() const
{
    return m_volume;
}

// 设置音量，并确保在 0 到 100 之间。
void RadioController::setVolume(int volume)
{
    // 防止外部传入超出有效范围的值。
    volume = std::clamp(volume, 0, 100);

    // 数值未变化时不重复发送通知和保存。
    if (m_volume == volume)
        return;

    m_volume = volume;
    // 通知 QML 音量属性已变化。
    emit volumeChanged();
    // 保存更新后的设置。
    save();
}

// 返回当前静噪值。
int RadioController::squelch() const
{
    return m_squelch;
}

// 设置静噪值，并确保在 0 到 100 之间。
void RadioController::setSquelch(int squelch)
{
    squelch = std::clamp(squelch, 0, 100);

    if (m_squelch == squelch)
        return;

    m_squelch = squelch;
    emit squelchChanged();
    save();
}

// 返回当前发射功率档位。
int RadioController::power() const
{
    return m_power;
}

// 设置发射功率档位，并限制在 1 到 5 之间。
void RadioController::setPower(int power)
{
    power = std::clamp(power, 1, 5);

    if (!m_model || m_model->rowCount() == 0)
        return;

    if (m_model->channel(m_channelIndex).power == power)
        return;

    m_model->setChannelPower(m_channelIndex, power);
}

// 返回当前是否正在发射。
bool RadioController::transmitting() const
{
    return m_transmitting;
}

// 返回当前电量百分比。
int RadioController::battery() const
{
    return m_battery;
}
// 返回当前模拟信号强度。
int RadioController::signalStrength() const
{
    return m_signalStrength;
}
// 返回当前设备温度。
int RadioController::temperature() const
{
    return m_temperature;
}

// 返回是否启用按键声音。
bool RadioController::keySound() const
{
    return m_keySound;
}

// 设置是否启用按键声音。
void RadioController::setKeySound(bool enabled)
{
    if (m_keySound == enabled)
        return;

    m_keySound = enabled;
    emit keySoundChanged();
    save();
}

// 返回当前屏幕亮度。
int RadioController::brightness() const
{
    return m_brightness;
}

// 设置屏幕亮度，并限制在 20 到 100 之间。
void RadioController::setBrightness(int brightness)
{
    brightness = std::clamp(brightness, 20, 100);

    if (m_brightness == brightness)
        return;

    m_brightness = brightness;
    emit brightnessChanged();
    save();
}

// 返回当前语言标识。
QString RadioController::language() const
{
    return m_language;
}

// 设置当前语言标识。
void RadioController::setLanguage(const QString &language)
{
    if (m_language == language)
        return;

    m_language = language;
    emit languageChanged();
    save();
}

bool RadioController::passwordEnabled() const
{
    return !m_startupPasswordHash.isEmpty()
        && !m_startupPasswordSalt.isEmpty();
}

bool RadioController::verifyStartupPassword(
    const QString &password) const
{
    if (!passwordEnabled())
        return true;

    return passwordHash(
        password,
        m_startupPasswordSalt,
        m_passwordIterations
    ) == m_startupPasswordHash;
}

bool RadioController::configureStartupPassword(
    const QString &currentPassword,
    const QString &newPassword,
    const QString &confirmPassword)
{
    if (passwordEnabled()
        && !verifyStartupPassword(currentPassword)) {
        emit warningMessage(QStringLiteral("当前密码错误"));
        return false;
    }

    if (newPassword.length() < 4) {
        emit warningMessage(QStringLiteral("密码长度不能少于 4 位"));
        return false;
    }

    if (newPassword != confirmPassword) {
        emit warningMessage(QStringLiteral("两次输入的密码不一致"));
        return false;
    }

    m_startupPasswordSalt = createPasswordSalt();
    m_passwordIterations = 50000;
    m_startupPasswordHash = passwordHash(
        newPassword,
        m_startupPasswordSalt,
        m_passwordIterations
    );

    emit startupPasswordChanged();
    save();

    return true;
}

bool RadioController::clearStartupPassword(
    const QString &currentPassword)
{
    if (!passwordEnabled())
        return true;

    if (!verifyStartupPassword(currentPassword)) {
        emit warningMessage(QStringLiteral("当前密码错误"));
        return false;
    }

    m_startupPasswordSalt.clear();
    m_startupPasswordHash.clear();
    m_passwordIterations = 50000;

    emit startupPasswordChanged();
    emit warningMessage(QStringLiteral("开机密码已清除"));
    save();

    return true;
}

// 切换到下一个信道，末尾信道之后循环到第一个信道。
void RadioController::nextChannel()
{
    // 没有信道时不能执行切换。
    if (m_model->rowCount() == 0)
        return;
    // 使用取模运算实现循环切换。
    selectChannel((m_channelIndex + 1) % m_model->rowCount());
}

// 切换到上一个信道，开头信道之前循环到最后一个信道。
void RadioController::previousChannel()
{
    if (m_model->rowCount() == 0)
        return;

    const int count = m_model->rowCount();
    // 加上 count 是为了避免负数取模。
    selectChannel((m_channelIndex - 1 + count) % count);
}

// 选择指定索引的信道。
void RadioController::selectChannel(int index)
{
    // 忽略越界的信道索引。
    if (index < 0 || index >= m_model->rowCount())
        return;

    // 切换信道前，先停止当前发射状态。
    if (m_transmitting)
        setPttPressed(false);

    // 如果目标信道就是当前信道，则不需要更新。
    if (m_channelIndex == index)
        return;

    m_channelIndex = index;
    // 同步目标信道中记录的功率设置。
    updateCurrentChannelPower();
    // 通知 QML 当前信道信息已经变化。
    emit channelChanged();
    // 保存当前选中的信道。
    save();
}

// 设置 PTT 按钮的按下或释放状态。
void RadioController::setPttPressed(bool pressed)
{
    if (pressed && m_scanning) {
        emit warningMessage(QStringLiteral("扫描时不能发射"));
        return;
    }
    // 电量耗尽时禁止开始发射。
    if (pressed && m_battery <= 0) {
        emit warningMessage(QStringLiteral("电量不足，无法发射"));
        return;
    }
    // 温度过高时禁止开始发射。
    if (pressed && m_temperature >= 70) {
        emit warningMessage(QStringLiteral("设备温度过高，禁止发射"));
        return;
    }

    // 当前状态已经一致时无需重复处理。
    if (m_transmitting == pressed)
        return;
    // 更新发射状态。
    m_transmitting = pressed;
    // 通知 QML 发射状态已变化。
    emit transmittingChanged();
}

// 把数据保存到sqlite数据库
void RadioController::save()
{
    if (!m_database.isOpen()) {
        qWarning() << "Cannot save: database is not open";
        return;
    }

    QSqlQuery query(m_database);

    if (!m_database.transaction()) {
        qWarning() << "Begin transaction failed:"
                   << m_database.lastError().text();
        return;
    }

    const QMap<QString, QVariant> settings = {
        {QStringLiteral("currentChannel"), m_channelIndex},
        {QStringLiteral("volume"), m_volume},
        {QStringLiteral("squelch"), m_squelch},
        {QStringLiteral("battery"), m_battery},
        {QStringLiteral("keySound"), m_keySound},
        {QStringLiteral("brightness"), m_brightness},
        {QStringLiteral("language"), m_language},
        {QStringLiteral("startupPasswordSalt"),
         m_startupPasswordSalt},
        {QStringLiteral("startupPasswordHash"),
         m_startupPasswordHash},
        {QStringLiteral("startupPasswordIterations"),
         m_passwordIterations}
    };

    query.prepare(QStringLiteral(
        "INSERT INTO settings (key, value) VALUES (?, ?) "
        "ON CONFLICT(key) DO UPDATE SET value = excluded.value"));

    for (auto it = settings.cbegin(); it != settings.cend(); ++it) {
        query.bindValue(0, it.key());
        query.bindValue(1, it.value().toString());

        if (!query.exec()) {
            qWarning() << "Save setting failed:"
                       << query.lastError().text();
            m_database.rollback();
            return;
        }
    }

    if (!query.exec(QStringLiteral("DELETE FROM channels"))) {
        qWarning() << "Clear channels failed:"
                   << query.lastError().text();
        m_database.rollback();
        return;
    }

    query.prepare(QStringLiteral(
        "INSERT INTO channels "
        "(position, channel_id, group_name, name, frequency, power, bandwidth) "
        "VALUES (?, ?, ?, ?, ?, ?, ?)"));

    for (int index = 0; index < m_model->rowCount(); ++index) {
        const QVariantMap channel =
            m_model->channelData(index);

        query.bindValue(0, index);
        query.bindValue(1, channel.value(QStringLiteral("channelId")));
        query.bindValue(2, channel.value(QStringLiteral("group")));
        query.bindValue(3, channel.value(QStringLiteral("name")));
        query.bindValue(4, channel.value(QStringLiteral("frequency")));
        query.bindValue(5, channel.value(QStringLiteral("power")));
        query.bindValue(6, channel.value(QStringLiteral("bandwidth")));

        if (!query.exec()) {
            qWarning() << "Save channel failed:"
                       << query.lastError().text();
            m_database.rollback();
            return;
        }
    }

    if (!m_database.commit()) {
        qWarning() << "Commit failed:"
                   << m_database.lastError().text();
        m_database.rollback();
    }
}






// 每秒执行一次，用于模拟温度、电量和信号强度变化。
void RadioController::simulateTick()
{
    // 增加定时器累计次数，用于实现周期性操作。
    ++m_tickCount;

    // 根据设备是否正在发射分别模拟不同状态。
    if (m_transmitting) {
        // 发射时温度每秒升高 2°C，最高为 90°C。
        if (m_temperature < 90)
            m_temperature = std::min(90, m_temperature + 2);
        
        // 发射时每两秒消耗 1% 电量。
        if (m_tickCount % 2 == 0 && m_battery > 0)
            --m_battery;
        
        // 电量耗尽后自动停止发射。
        if (m_battery == 0) {
            setPttPressed(false);
            emit warningMessage(QStringLiteral("电量耗尽，已停止发射"));
        // 温度过高后自动停止发射。
        } else if (m_temperature >= 70) {
            setPttPressed(false);
            emit warningMessage(QStringLiteral("温度过高，已停止发射"));
        }
    } else {
        // 空闲时每秒降低 1°C，最低温度为 25°C。
        if (m_temperature > 25)
            --m_temperature;

        // 空闲时每 30 秒消耗 1% 电量。
        if (m_tickCount % 30 == 0 && m_battery > 0)
            --m_battery;
    }

    // 根据静噪值随机生成 0 到指定上限之间的信号强度。
    // 静噪越高，可生成的最大信号强度通常越低。
    const int randomSignal =
        QRandomGenerator::global()->bounded(
            std::max(1, 5 - m_squelch / 25)
        );

    // 仅在信号强度变化时通知 QML。
    if (m_signalStrength != randomSignal) {
        m_signalStrength = randomSignal;
        emit signalStrengthChanged();
    }

    // 通知 QML 刷新温度和电量。
    emit temperatureChanged();
    emit batteryChanged();

    // 每五秒保存一次模拟状态，避免每秒写入文件。
    if (m_tickCount % 5 == 0)
        save();
}

// 从sqlite数据库加载信道和设置。
void RadioController::load()
{
    if (!m_database.isOpen())
        return;

    QMap<QString, QString> settings;
    QSqlQuery query(m_database);

    if (!query.exec(QStringLiteral(
            "SELECT key, value FROM settings"))) {
        qWarning() << "Load settings failed:"
                   << query.lastError().text();
        return;
    }

    while (query.next()) {
        settings.insert(
            query.value(0).toString(),
            query.value(1).toString());
    }

    m_channelIndex =
        settings.value(QStringLiteral("currentChannel"), "0").toInt();

    m_volume = std::clamp(
        settings.value(QStringLiteral("volume"), "50").toInt(),
        0,
        100);

    m_squelch = std::clamp(
        settings.value(QStringLiteral("squelch"), "30").toInt(),
        0,
        100);

    m_battery = std::clamp(
        settings.value(QStringLiteral("battery"), "100").toInt(),
        0,
        100);

    m_keySound =
        settings.value(QStringLiteral("keySound"), "1") != "0";

    m_brightness = std::clamp(
        settings.value(QStringLiteral("brightness"), "80").toInt(),
        20,
        100);

    m_language = settings.value(
        QStringLiteral("language"),
        QStringLiteral("zh_CN"));

    m_startupPasswordSalt =
        settings.value(QStringLiteral("startupPasswordSalt"));

    m_startupPasswordHash =
        settings.value(QStringLiteral("startupPasswordHash"));

    m_passwordIterations = std::clamp(
        settings.value(
            QStringLiteral("startupPasswordIterations"),
            QStringLiteral("50000")).toInt(),
        1000,
        100000);

    if (!query.exec(QStringLiteral(
            "SELECT channel_id, group_name, name, frequency, "
            "power, bandwidth "
            "FROM channels ORDER BY position"))) {
        qWarning() << "Load channels failed:"
                   << query.lastError().text();
        return;
    }

    QJsonArray channels;

    while (query.next()) {
        QJsonObject channel;
        channel["id"] = query.value(0).toInt();
        channel["group"] = query.value(1).toString();
        channel["name"] = query.value(2).toString();
        channel["frequency"] = query.value(3).toDouble();
        channel["power"] = query.value(4).toInt();
        channel["bandwidth"] = query.value(5).toDouble();
        channels.append(channel);
    }

    if (!channels.isEmpty())
        m_model->loadFromJson(channels);
    else
        m_model->addDefaultChannels();
}

// 返回本地配置文件的完整路径。
QString RadioController::storagePath() const
{
    // AppDataLocation 是操作系统为当前应用提供的可写数据目录。
    return QDir(
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
    ).filePath(QStringLiteral("radio-demo.sqlite"));
}

// 将当前信道索引限制到有效范围内。
void RadioController::normalizeChannelIndex()
{
    // 没有信道时只能使用索引 0，并通知界面更新。
    if (m_model->rowCount() == 0) {
        m_channelIndex = 0;
        emit channelChanged();
        return;
    }

    // 删除信道或加载旧配置后，当前索引可能越界，因此需要校正。
    m_channelIndex = std::clamp(
        m_channelIndex,
        0,
        m_model->rowCount() - 1
    );
    // 索引校正后同步当前信道功率。
    updateCurrentChannelPower();
    // 当前信道可能已经发生变化，需要刷新 QML。
    emit channelChanged();
}
// 将当前信道中保存的功率同步到控制器。
void RadioController::updateCurrentChannelPower()
{
    // 模型中没有信道时无法读取功率。
    if (m_model->rowCount() == 0)
        return;
    
    // 读取信道功率并限制在合法档位范围内。
    const int channelPower = std::clamp(
        m_model->channel(m_channelIndex).power,
        1,
        5
    );
    // 仅在功率实际变化时更新并通知 QML。
    if (m_power != channelPower) {
        m_power = channelPower;
        emit powerChanged();
    }
}
// 电池充电函数
void RadioController::chargeBattery()
{
    if (m_transmitting)
        setPttPressed(false);

    if (m_battery == 100)
        return;

    m_battery = 100;

    emit batteryChanged();
    emit warningMessage(QStringLiteral("电池已充满"));
    save();
}

// 打开数据库连接
bool RadioController::openDatabase()
{
    if (QSqlDatabase::contains(
            QStringLiteral("radio-demo-connection")))
        m_database = QSqlDatabase::database(
            QStringLiteral("radio-demo-connection"));
    else
        m_database = QSqlDatabase::addDatabase(
            QStringLiteral("QSQLITE"),
            QStringLiteral("radio-demo-connection"));

    m_database.setDatabaseName(storagePath());

    if (!m_database.open()) {
        qWarning() << "Open SQLite failed:"
                   << m_database.lastError().text();
        return false;
    }

    return true;
}
// 创建数据表
bool RadioController::createTables()
{
    if (!m_database.isOpen())
        return false;

    QSqlQuery query(m_database);

    if (!query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS settings ("
        "key TEXT PRIMARY KEY, "
        "value TEXT"
        ")"))) {
        qWarning() << "Create settings table failed:"
                   << query.lastError().text();
        return false;
    }

    if (!query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS channels ("
        "position INTEGER PRIMARY KEY, "
        "channel_id INTEGER NOT NULL, "
        "group_name TEXT NOT NULL, "
        "name TEXT NOT NULL, "
        "frequency REAL NOT NULL, "
        "power INTEGER NOT NULL, "
        "bandwidth REAL NOT NULL"
        ")"))) {
        qWarning() << "Create channels table failed:"
                   << query.lastError().text();
        return false;
    }

    return true;
}
// 增加扫描状态接口
bool RadioController::scanning() const
{
    return m_scanning;
}

void RadioController::toggleScanning()
{
    if (m_scanning)
        stopScanning();
    else
        startScanning();
}
// 开始扫描信道
void RadioController::startScanning()
{
    if (m_scanning)
        return;

    if (m_model->rowCount() <= 1) {
        emit warningMessage(QStringLiteral("至少需要两个信道才能扫描"));
        return;
    }

    if (m_transmitting) {
        emit warningMessage(QStringLiteral("发射时不能扫描信道"));
        return;
    }

    m_scanning = true;
    emit scanningChanged();

    m_scanTimer.start();
}
// 停止扫描信道
void RadioController::stopScanning()
{
    if (!m_scanning)
        return;

    m_scanTimer.stop();
    m_scanning = false;

    emit scanningChanged();
}

// 每次扫描操作
void RadioController::scanTick()
{
    if (!m_scanning)
        return;

    if (m_model->rowCount() <= 1) {
        stopScanning();
        return;
    }

    if (m_signalStrength >= m_scanSignalThreshold) {
        const QString foundChannel = channelName();

        stopScanning();
        emit warningMessage(
            QStringLiteral("已在信道 “%1” 发现信号")
                .arg(foundChannel)
        );
        return;
    }

    nextChannel();
}