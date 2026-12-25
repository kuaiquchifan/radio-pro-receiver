import QtQuick
import QtQuick.Controls
import QtMultimedia
import RadioDemo.Backend 1.0

Button {
    id: scanButton
    SoundEffect {
        id: keySound
        source: "qrc:/sounds/key-click.wav"
        volume: 0.35
    }

    width: parent.width
    height: 100

    text: Radio.scanning
        ? qsTr("正在扫描")
        : qsTr("开始扫描")

    enabled:
        ChannelModel.rowCount() > 1
        && !Radio.transmitting

    onClicked: {
        if (Radio.keySound)
            keySound.play()

        Radio.toggleScanning()
    }

    background: Rectangle {
        radius: 20

        color: {
            if (!scanButton.enabled)
                return "#454b4e"

            if (Radio.scanning)
                return scanButton.down ? "#1769a8" : "#2388cf"

            return scanButton.down ? "#277b59" : "#2d9b6a"
        }

        border.color: Radio.scanning ? "#78caff" : "#79e1aa"
        border.width: Radio.scanning ? 4 : 1
    }

    contentItem: Item {
        implicitWidth: contentColumn.implicitWidth
        implicitHeight: contentColumn.implicitHeight

        Column {
            id: contentColumn
            anchors.centerIn: parent
            spacing: 5

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: scanButton.text
                color: "#ffffff"
                font.pixelSize: 21
                font.bold: true
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: Radio.scanning
                    ? qsTr("点击停止扫描")
                    : qsTr("搜索当前信道列表")
                color: Radio.scanning
                    ? "#d4efff"
                    : "#d6f8e6"
                font.pixelSize: 12
            }
        }
    }
}