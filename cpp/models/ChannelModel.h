#pragma once
#include <QtQml/qqmlregistration.h>
#include <QAbstractListModel>
#include <QJsonArray>
#include <QString>
#include <QVariantMap>
#include <QVector>

// 信道列表模型。
class ChannelModel : public QAbstractListModel
{
    // 启用 Qt 元对象系统，支持信号、槽和 QML 交互。
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    QML_UNCREATABLE("ChannelModel is provided by C++")

public:
    // 单个信道的数据结构。
    struct Channel
    {
        // 信道唯一编号。
        int id = 0;

        // 信道所属分组。
        QString group;

        // 信道名称。
        QString name;

        // 信道工作频率，单位通常为 MHz。
        double frequency = 438.5;

        // 发射功率档位，默认值为 5。
        int power = 5;

        // 信道带宽，单位通常为 kHz。
        double bandwidth = 12.5;
    };

    // 构造信道模型。
    explicit ChannelModel(QObject *parent = nullptr);

    // 模型数据角色
    enum Roles
    {
        // 信道唯一编号角色。
        IdRole = Qt::UserRole + 1,

        // 信道分组角色。
        GroupRole,

        // 信道名称角色。
        NameRole,

        // 信道频率角色。
        FrequencyRole,

        // 发射功率角色。
        PowerRole,

        // 信道带宽角色。
        BandwidthRole
    };
    
    // 返回指定父索引下的数据项数量。
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    // 根据模型索引和角色返回对应数据。
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    // 返回自定义角色与 QML 属性名之间的映射。
    QHash<int, QByteArray> roleNames() const override;
    
    // 向模型末尾添加新信道。
    Q_INVOKABLE void addChannel(
        const QString &name,
        double frequency,
        const QString &group,
        int power,
        double bandwidth);

    // 更新指定索引处的信道信息。
    Q_INVOKABLE void updateChannel(
        int index,
        const QString &name,
        double frequency,
        const QString &group,
        int power,
        double bandwidth);

    // 删除指定索引处的信道。
    Q_INVOKABLE void removeChannel(int index);
    
    // 更新信道功率的方法，指定索引和新的功率值。
    Q_INVOKABLE void setChannelPower(int index, int power);

    // 获取指定信道的键值数据。
    Q_INVOKABLE QVariantMap channelData(int index) const;
    
    // 获取指定索引处的信道对象引用。
    const Channel &channel(int index) const;
    
    // 将全部信道序列化为 JSON 数组。
    QJsonArray toJson() const;
    // 从 JSON 数组恢复全部信道数据。
    void loadFromJson(const QJsonArray &array);
    // 添加一组预设的默认信道。
    void addDefaultChannels();

private:
    // 判断索引是否在当前信道列表范围内。
    bool isValidIndex(int index) const;
    // 生成下一个可用的信道 ID。
    int nextId() const;
    // 当前模型维护的全部信道数据。
    QVector<Channel> m_channels;
};