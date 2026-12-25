import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0

Rectangle {
    id: root
    property color displayColor: "#17301d"
    property real brightness: Radio.brightness / 100.0

    property bool swipeEnabled: true
    property real swipeThreshold: 60

    signal channelSwipe(int direction)

    implicitHeight: 250
    radius: 22
    color: Qt.rgba(
        0.714,
        0.863,
        0.486,
        0.35 + brightness * 0.65
    )
    opacity: 0.6 + brightness * 0.4
    // color: "#b6dc7c"
    border.color: "#dbf3ae"
    border.width: 2

    // 滑动切换 
    DragHandler {
        id: channelSwipeHandler

        enabled: root.swipeEnabled && ChannelModel.rowCount() > 1
        target: null
        dragThreshold: 12

        xAxis.enabled: true
        yAxis.enabled: false

        property real lastTranslation: 0

        onActiveChanged: {
            if (active) {
                lastTranslation = 0
                return
            }

            if (Math.abs(lastTranslation) < root.swipeThreshold)
                return

            root.channelSwipe(lastTranslation < 0 ? 1 : -1)
        }

        onTranslationChanged: {
            if (active)
                lastTranslation = translation.x
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 8

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: {
                    if (Radio.scanning)
                        return qsTr("SCAN 扫描中")

                    return Radio.transmitting
                        ? qsTr("TX 发射中")
                        : qsTr("RX 接收")
                }
                color: Radio.scanning ? "#8b4b00" : root.displayColor
                font.bold: true
                font.pixelSize: 16
            }

            Item {
                Layout.fillWidth: true
            }

            Row {
                spacing: 3

                Repeater {
                    model: 5

                    Rectangle {
                        width: 6
                        height: 6 + index * 3
                        anchors.bottom: parent.bottom
                        radius: 1
                        color: index <= Radio.signalStrength
                            ? root.displayColor
                            : "#799858"
                    }
                }
            }

            Label {
                text: Radio.battery + "%"
                color: root.displayColor
                font.bold: true
            }
        }

        Label {
            Layout.alignment: Qt.AlignHCenter
            text: Radio.channelName
            color: root.displayColor
            font.pixelSize: 18
        }

        Label {
            Layout.alignment: Qt.AlignHCenter
            text: Radio.frequency.toFixed(4)
            color: "#102015"
            font.pixelSize: 48
            font.bold: true
        }

        RowLayout {
            Layout.alignment: Qt.AlignHCenter
            spacing: 12

            Label {
                text: qsTr("CH %1").arg(Radio.channelIndex + 1)
                color: root.displayColor
                font.bold: true
                font.pixelSize: 17
            }

            Label {
                text: "MHz"
                color: root.displayColor
                font.pixelSize: 17
            }

            Rectangle {
                width: 1
                height: 16
                color: "#6f8e50"
            }

            Label {
                text: Radio.channelGroup
                color: root.displayColor
            }
        }

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: qsTr("功率 %1 W").arg(Radio.power)
                color: root.displayColor
            }

            Item {
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("温度 %1 ℃").arg(Radio.temperature)
                color: Radio.temperature >= 60 ? "#9a1717" : root.displayColor
                font.bold: Radio.temperature >= 60
            }
        }
    }
}