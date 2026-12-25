import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0

Rectangle {
    id: root

    implicitHeight: 46
    radius: 13
    color: "#161d21"
    border.color: "#2b373d"

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 14
        anchors.rightMargin: 14
        spacing: 12

        Rectangle {
            width: 8
            height: 8
            radius: 4
            color: Radio.transmitting ? "#ff625c" : "#64db91"

            SequentialAnimation on opacity {
                loops: Animation.Infinite
                running: Radio.transmitting

                NumberAnimation {
                    to: 0.25
                    duration: 450
                }

                NumberAnimation {
                    to: 1
                    duration: 450
                }
            }
        }

        Label {
            text: Radio.transmitting
                ? qsTr("发射中")
                : qsTr("待机接收")
            color: Radio.transmitting ? "#ff817b" : "#69d58d"
            font.bold: true
        }

        Item {
            Layout.fillWidth: true
        }

        Label {
            text: Radio.temperature + " ℃"
            color: Radio.temperature >= 60 ? "#ff817b" : "#a9b5ba"
        }

        Label {
            text: qsTr("电量 %1%").arg(Radio.battery)
            color: Radio.battery <= 20 ? "#ff817b" : "#a9b5ba"
        }
    }
}