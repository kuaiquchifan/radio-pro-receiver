import QtQuick
import QtQuick.Controls
import RadioDemo.Backend 1.0
import QtMultimedia

Button {
    id: root

    SoundEffect {
        id: keySound
        source: "qrc:/sounds/key-click.wav"
        volume: 0.35
    }

    // 方向属性：
    // 小于 0 表示上一信道；其他值表示下一信道
    property int direction: 1
    // 高度
    implicitHeight: 56
    // 文字内容，qsTr() 用于支持文本翻译
    text: direction < 0 ? qsTr("上一信道") : qsTr("下一信道")
    // 仅当信道数量大于 1 时启用按钮
    enabled: ChannelModel.rowCount() > 1
    
    // 按钮被点击时执行
    onClicked: {
        if (Radio.keySound)
            keySound.play()
        // direction 小于 0 时切换到上一信道
        if (direction < 0)
            Radio.previousChannel()
        // 否则切换到下一信道
        else
            Radio.nextChannel()
    }

    hoverEnabled: true

    background: Rectangle {
        radius: 14
        color: root.down? "#334249": root.hovered? "#29363d": "#202a30"
        border.color: root.hovered ? "#55717d" : "#3a4a52"
    }

    contentItem: Row {
        // 将整行内容在按钮中水平、垂直居中
        anchors.centerIn: parent
        // 图标和文字之间留出 8 像素间距
        spacing: 8
        
        // 信道方向图标
        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: root.direction < 0 ? "◀" : "▶"
            color: "#6fd99b"
            font.pixelSize: 17
            font.bold: true
        }
        // 按钮文字
        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: root.text
            color: "#edf3f5"
            font.bold: true
        }
    }
}