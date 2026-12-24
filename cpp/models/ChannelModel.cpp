#include "ChannelModel.h"

#include <QJsonObject>
#include <algorithm>

// 构造信道数据模型。
ChannelModel::ChannelModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

// 返回模型中的信道数量
int ChannelModel::rowCount(const QModelIndex &parent) const
{
    // 当前模型是扁平列表，不包含子项。
    if (parent.isValid())
        return 0;
    
    // QList 的大小转换为 Qt 模型要求的 int 类型。
    return static_cast<int>(m_channels.size());
}

// 根据模型索引和数据角色返回信道数据。
QVariant ChannelModel::data(const QModelIndex &index, int role) const
{
    // 防止通过无效索引或越界行号访问信道。
    if (!index.isValid() || index.row() < 0 || index.row() >= m_channels.size())
        return {};
    
    // 获取索引对应的信道记录。
    const Channel &channel = m_channels.at(index.row());
    
    // 根据 Qt 视图或 QML 请求的角色返回对应字段。
    switch (role) {
    // 默认显示文本使用信道名称。
    case Qt::DisplayRole:
    case NameRole:
        return channel.name;
    // 返回信道唯一编号id。
    case IdRole:
        return channel.id;
    // 返回信道所属分组。
    case GroupRole:
        return channel.group;
    // 返回信道频率。
    case FrequencyRole:
        return channel.frequency;
    // 返回信道发射功率。
    case PowerRole:
        return channel.power;
    // 返回信道带宽。
    case BandwidthRole:
        return channel.bandwidth;
    // 未定义的角色不返回数据。
    default:
        return {};
    }
}

// 定义可在 QML 或视图代理中使用的角色名称
QHash<int, QByteArray> ChannelModel::roleNames() const
{
    return {
        {IdRole, "channelId"},       // 信道 ID。
        {GroupRole, "group"},        // 分组名称。
        {NameRole, "name"},          // 信道名称。
        {FrequencyRole, "frequency"},// 信道频率。
        {PowerRole, "power"},        // 发射功率。
        {BandwidthRole, "bandwidth"} // 信道带宽。
    };
}

// 向模型末尾添加一个新信道。
void ChannelModel::addChannel(
    const QString &name,
    double frequency,
    const QString &group,
    int power,
    double bandwidth)
{
    // 不允许添加空名称信道。
    if (name.trimmed().isEmpty())
        return;
    
    // 新信道将插入到列表末尾。
    const int index = static_cast<int>(m_channels.size());
    
    // 通知视图即将插入一行，使视图能够正确同步。
    beginInsertRows(QModelIndex(), index, index);
    
    // 创建并填充信道数据。
    Channel channel;
    channel.id = nextId();
    channel.name = name.trimmed();
    channel.frequency = frequency;
    channel.group = group.trimmed().isEmpty() ? QStringLiteral("常规组") : group.trimmed();
    // 将功率限制在允许的范围内。
    channel.power = std::clamp(power, 1, 5);
    channel.bandwidth = bandwidth;
    
    // 将新信道加入内部列表。
    m_channels.append(channel);
    // 通知视图插入操作已经完成。
    endInsertRows();
}

// 更新指定索引处的信道数据。
void ChannelModel::updateChannel(
    int index,
    const QString &name,
    double frequency,
    const QString &group,
    int power,
    double bandwidth)
{
    // 索引无效或名称为空时不执行更新。
    if (!isValidIndex(index) || name.trimmed().isEmpty())
        return;
    
    // 获取待修改的信道引用，并逐项更新字段。
    Channel &channel = m_channels[index];
    channel.name = name.trimmed();
    channel.frequency = frequency;
    channel.group = group.trimmed().isEmpty() ? QStringLiteral("常规组") : group.trimmed();
    channel.power = std::clamp(power, 1, 5);
    channel.bandwidth = bandwidth;
    
    // 创建被修改行的模型索引。
    const QModelIndex changedIndex = createIndex(index, 0);
    // 仅通知发生变化的数据角色，ID 保持不变。
    emit dataChanged(changedIndex, changedIndex, {
        GroupRole,
        NameRole,
        FrequencyRole,
        PowerRole,
        BandwidthRole
    });
}

// 删除指定索引处的信道。
void ChannelModel::removeChannel(int index)
{
    // 索引无效时不执行删除操作。
    if (!isValidIndex(index))
        return;

    // 通知视图即将删除一行，使视图能够正确同步。
    beginRemoveRows(QModelIndex(), index, index);
    // 从内部列表中移除信道。
    m_channels.removeAt(index);
    // 通知视图删除操作已经完成。
    endRemoveRows();
}

// 将指定索引处的信道转换为 QVariantMap。
QVariantMap ChannelModel::channelData(int index) const
{
    // // 索引无效时返回空数据。
    if (!isValidIndex(index))
        return {};
    
    // 获取目标信道。
    const Channel &channel = m_channels.at(index);
    
    // 构造可直接暴露给 QML 的键值数据。
    return {
        {QStringLiteral("channelId"), channel.id},
        {QStringLiteral("group"), channel.group},
        {QStringLiteral("name"), channel.name},
        {QStringLiteral("frequency"), channel.frequency},
        {QStringLiteral("power"), channel.power},
        {QStringLiteral("bandwidth"), channel.bandwidth}
    };
}
// 返回指定索引处的信道引用。
const ChannelModel::Channel &ChannelModel::channel(int index) const
{
    // 用于索引无效时返回的默认信道。
    static const Channel invalidChannel;
    // 根据索引有效性返回实际信道或默认信道。
    return isValidIndex(index) ? m_channels.at(index) : invalidChannel;
}

// 将当前全部信道序列化为 JSON 数组
QJsonArray ChannelModel::toJson() const
{
    // 用于保存全部序列化结果的 JSON 数组
    QJsonArray array;
    
    // 依次将每个信道转换为 JSON 对象。
    for (const Channel &channel : m_channels) {
        QJsonObject object;
        // 写入信道的各个字段。
        object["id"] = channel.id;
        object["group"] = channel.group;
        object["name"] = channel.name;
        object["frequency"] = channel.frequency;
        object["power"] = channel.power;
        object["bandwidth"] = channel.bandwidth;
        // 将当前信道追加到结果数组。
        array.append(object);
    }

    return array;
}
// 从 JSON 数组加载全部信道数据。
void ChannelModel::loadFromJson(const QJsonArray &array)
{
    // 通知视图模型数据即将被整体重置。
    beginResetModel();

    // 丢弃当前已有的全部信道。
    m_channels.clear();

    // 遍历 JSON 数组并逐项恢复信道。
    for (const QJsonValue &value : array) {
        // 将数组元素转换为 JSON 对象。
        const QJsonObject object = value.toObject();

        // 忽略无法转换为有效对象或为空的元素。
        if (object.isEmpty())
            continue;

        // 从 JSON 字段构造信道；缺少字段时采用预设默认值。
        Channel channel;
        channel.id = object["id"].toInt(nextId());
        channel.group = object["group"].toString(QStringLiteral("常规组"));
        channel.name = object["name"].toString(QStringLiteral("未命名信道"));
        channel.frequency = object["frequency"].toDouble(438.5);
        channel.power = object["power"].toInt(5);
        channel.bandwidth = object["bandwidth"].toDouble(12.5);

        // 将恢复后的信道加入内部列表。
        m_channels.append(channel);
    }

    // 通知视图模型重置已经完成。
    endResetModel();
}

// 更新信道功率的方法
void ChannelModel::setChannelPower(int index, int power)
{
    if (!isValidIndex(index))
        return;

    power = std::clamp(power, 1, 5);

    Channel &channel = m_channels[index];

    if (channel.power == power)
        return;

    channel.power = power;

    const QModelIndex changedIndex = createIndex(index, 0);
    emit dataChanged(changedIndex, changedIndex, {PowerRole});
}


// 添加一组预设的默认信道。
void ChannelModel::addDefaultChannels()
{
    addChannel(QStringLiteral("日常通话"), 438.5000, QStringLiteral("常规组"), 5, 12.5);
    addChannel(QStringLiteral("车队调度"), 439.1250, QStringLiteral("常规组"), 2, 12.5);
    addChannel(QStringLiteral("应急通信"), 433.5000, QStringLiteral("应急组"), 5, 25.0);
}
// 判断索引是否位于当前信道列表的有效范围内
bool ChannelModel::isValidIndex(int index) const
{
    // 有效索引必须大于等于 0，且小于当前信道数量。
    return index >= 0 && index < m_channels.size();
}
// 计算下一个可用的信道 ID。
int ChannelModel::nextId() const
{
    // 记录当前已使用的最大信道 ID。
    int maxId = 0;

    // 遍历全部信道，更新最大 ID。
    for (const Channel &channel : m_channels)
        maxId = std::max(maxId, channel.id);

    // 新 ID 始终大于已有 ID。
    return maxId + 1;
}