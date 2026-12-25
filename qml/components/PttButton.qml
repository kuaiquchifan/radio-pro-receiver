import QtQuick
import QtQuick.Controls
import QtMultimedia
import RadioDemo.Backend 1.0

Button {
    id: root
    SoundEffect {
        id: pttSound
        source: "qrc:/sounds/key-click.wav"
        volume: 0.25
    }

    implicitHeight: 100
    enabled: Radio.battery > 0 && Radio.temperature < 70 && !Radio.scanning
    text: Radio.transmitting ? qsTr("正在发射") : qsTr("按住 PTT 发射")

    onPressed: {
        if (Radio.keySound)
            pttSound.play()

        Radio.setPttPressed(true)
    }
    onReleased: Radio.setPttPressed(false)
    onCanceled: Radio.setPttPressed(false)

    background: Rectangle {
        radius: 20
        color: {
            if (!root.enabled)
                return "#4b4545"
            return root.down ? "#e73d33" : "#b82621"
        }
        border.color: root.down ? "#ffaaa4" : "#ff756d"
        border.width: Radio.transmitting ? 4 : 1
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
                text: root.text
                color: "#ffffff"
                font.pixelSize: 21
                font.bold: true
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: Radio.transmitting
                    ? qsTr("松开发送")
                    : qsTr("当前信道 %1").arg(Radio.channelName)
                color: "#ffd1cd"
                font.pixelSize: 12
            }
        }
    }
}