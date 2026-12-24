#pragma once
#include <QSqlDatabase>
#include <QtQml/qqmlregistration.h>
#include <QObject>
#include <QTimer>
#include <QString>

// 这里是前向声明：“后面会使用一个名为 ChannelModel 的类型”。不是继承
class ChannelModel;
// Qt 元对象系统
class RadioController : public QObject
{
    // 注册为 QML 单例
    Q_OBJECT
    QML_NAMED_ELEMENT(Radio)
    QML_SINGLETON
    QML_UNCREATABLE("Radio is provided by C++")

    // QML 属性接口
    Q_PROPERTY(int channelIndex READ channelIndex NOTIFY channelChanged)
    Q_PROPERTY(QString channelName READ channelName NOTIFY channelChanged)
    Q_PROPERTY(QString channelGroup READ channelGroup NOTIFY channelChanged)
    Q_PROPERTY(double frequency READ frequency NOTIFY channelChanged)

    Q_PROPERTY(int volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(int squelch READ squelch WRITE setSquelch NOTIFY squelchChanged)
    Q_PROPERTY(int power READ power WRITE setPower NOTIFY powerChanged)

    Q_PROPERTY(bool transmitting READ transmitting NOTIFY transmittingChanged)
    Q_PROPERTY(int battery READ battery NOTIFY batteryChanged)
    Q_PROPERTY(int signalStrength READ signalStrength NOTIFY signalStrengthChanged)
    Q_PROPERTY(int temperature READ temperature NOTIFY temperatureChanged)

    Q_PROPERTY(bool keySound READ keySound WRITE setKeySound NOTIFY keySoundChanged)
    Q_PROPERTY(int brightness READ brightness WRITE setBrightness NOTIFY brightnessChanged)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(bool passwordEnabled READ passwordEnabled NOTIFY startupPasswordChanged)

    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)

//  公共函数
public:
    explicit RadioController(ChannelModel *model, QObject *parent = nullptr);

    int channelIndex() const;
    QString channelName() const;
    QString channelGroup() const;
    double frequency() const;

    int volume() const;
    void setVolume(int volume);

    int squelch() const;
    void setSquelch(int squelch);

    int power() const;
    void setPower(int power);

    bool transmitting() const;
    int battery() const;
    int signalStrength() const;
    int temperature() const;

    bool keySound() const;
    void setKeySound(bool enabled);

    int brightness() const;
    void setBrightness(int brightness);

    QString language() const;
    void setLanguage(const QString &language);
    
    bool passwordEnabled() const;
    bool scanning() const;
    Q_INVOKABLE bool verifyStartupPassword(const QString &password) const;
    Q_INVOKABLE bool configureStartupPassword(const QString &currentPassword, const QString &newPassword, const QString &confirmPassword);
    Q_INVOKABLE bool clearStartupPassword(const QString &currentPassword);

    Q_INVOKABLE void nextChannel();
    Q_INVOKABLE void previousChannel();
    Q_INVOKABLE void selectChannel(int index);
    Q_INVOKABLE void setPttPressed(bool pressed);
    Q_INVOKABLE void chargeBattery();
    Q_INVOKABLE void save();
    
    Q_INVOKABLE void startScanning();
    Q_INVOKABLE void stopScanning();
    Q_INVOKABLE void toggleScanning();

// 状态变化通知
signals:
    void channelChanged();
    void volumeChanged();
    void squelchChanged();
    void powerChanged();
    void transmittingChanged();
    void batteryChanged();
    void signalStrengthChanged();
    void temperatureChanged();
    void keySoundChanged();
    void brightnessChanged();
    void languageChanged();
    void startupPasswordChanged();
    void scanningChanged();
    void warningMessage(const QString &message);

// 私有函数
private:
    void simulateTick();
    void load();
    QString storagePath() const;
    void normalizeChannelIndex();
    void updateCurrentChannelPower();

    bool openDatabase();
    bool createTables();
    void scanTick();
    
// 私有内部变量
    ChannelModel *m_model = nullptr;
    QTimer m_timer;

    int m_channelIndex = 0;
    int m_volume = 50;
    int m_squelch = 30;
    int m_power = 5;

    bool m_transmitting = false;
    int m_battery = 100;
    int m_signalStrength = 3;
    int m_temperature = 25;

    bool m_keySound = true;
    int m_brightness = 80;
    QString m_language = QStringLiteral("zh_CN");
    QString m_startupPasswordSalt;
    QString m_startupPasswordHash;
    int m_passwordIterations = 50000;

    int m_tickCount = 0;

    QSqlDatabase m_database;

    QTimer m_scanTimer;
    bool m_scanning = false;
    int m_scanSignalThreshold = 3;
};