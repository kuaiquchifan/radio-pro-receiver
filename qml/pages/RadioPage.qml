import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0
import "../components"

Page {
    id: root

    background: Rectangle {
        color: "#111518"
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: content.height + 32
        clip: true

        Column {
            id: content
            width: parent.width - 32
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 16
            spacing: 16

            RadioDisplay {
                width: parent.width
                implicitHeight: 250

                swipeEnabled: !Radio.scanning

                onChannelSwipe: direction => {
                    if (direction > 0)
                        Radio.nextChannel()
                    else
                        Radio.previousChannel()
                }
            }

            RowLayout {
                width: parent.width
                spacing: 14

                RoundButton {
                    enabled: !Radio.scanning
                    Layout.preferredWidth: 64
                    Layout.preferredHeight: 64
                    Layout.alignment: Qt.AlignVCenter
                    text: "◀"
                    font.pixelSize: 22
                    onClicked: Radio.previousChannel()
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    SpinBox {
                        enabled: !Radio.scanning
                        id: channelInput
                        Layout.fillWidth: true
                        Layout.preferredHeight: 45
                        from: 1
                        to: Math.max(1, ChannelModel.rowCount())
                        value: Radio.channelIndex + 1
                        editable: true

                        onValueModified: {
                            Radio.selectChannel(value - 1)
                        }
                    }

                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: qsTr("输入或选择信道")
                        color: "#9fa9ae"
                    }
                }

                RoundButton {
                    enabled: !Radio.scanning
                    Layout.preferredWidth: 64
                    Layout.preferredHeight: 64
                    Layout.alignment: Qt.AlignVCenter
                    text: "▶"
                    font.pixelSize: 22
                    onClicked: Radio.nextChannel()
                }
            }

            Rectangle {
                width: parent.width
                height: settingsColumn.height + 32
                radius: 18
                color: "#1b2328"

                Column {
                    id: settingsColumn
                    width: parent.width - 32
                    anchors.centerIn: parent
                    spacing: 16

                    RowLayout {
                        width: parent.width

                        Label {
                            text: qsTr("音量")
                            color: "#edf2f4"
                            Layout.preferredWidth: 55
                        }

                        Slider {
                            from: 0
                            to: 100
                            value: Radio.volume
                            stepSize: 1
                            Layout.fillWidth: true

                            onMoved: Radio.volume = Math.round(value)
                        }

                        Label {
                            text: Radio.volume
                            color: "#edf2f4"
                            Layout.preferredWidth: 36
                            horizontalAlignment: Text.AlignRight
                        }
                    }

                    RowLayout {
                        width: parent.width

                        Label {
                            text: qsTr("静噪")
                            color: "#edf2f4"
                            Layout.preferredWidth: 55
                        }

                        Slider {
                            from: 0
                            to: 100
                            value: Radio.squelch
                            stepSize: 1
                            Layout.fillWidth: true

                            onMoved: Radio.squelch = Math.round(value)
                        }

                        Label {
                            text: Radio.squelch
                            color: "#edf2f4"
                            Layout.preferredWidth: 36
                            horizontalAlignment: Text.AlignRight
                        }
                    }

                    RowLayout {
                        width: parent.width
                        spacing: 8

                        Label {
                            text: qsTr("功率")
                            color: "#edf2f4"
                            Layout.preferredWidth: 55
                        }

                        Slider {
                            from: 1
                            to: 5
                            value: Radio.power
                            stepSize: 1
                            snapMode: Slider.SnapAlways
                            Layout.fillWidth: true

                            onMoved: Radio.power = Math.round(value)
                        }

                        Label {
                            text: Radio.power + " W"
                            color: "#edf2f4"
                            Layout.preferredWidth: 45
                            horizontalAlignment: Text.AlignRight
                        }
                    }
                }
            }

            PttButton {
                width: parent.width
            }

            ScanButton {
                width: parent.width
            }
        }
    }

    onVisibleChanged: {
        if (!visible)
            Radio.stopScanning()
    }
}