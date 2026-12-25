import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0
import "../components"

Page {
    id: root

    signal navigateTo(int pageIndex)

    padding: 0

    background: Rectangle {
        color: "#0d1114"
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: content.height + 40
        clip: true

        Column {
            id: content

            width: parent.width - 32
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 16
            spacing: 18

            StatusBar {
                width: parent.width
            }

            RowLayout {
                width: parent.width
                spacing: 16

                Column {
                    Layout.fillWidth: true
                    spacing: 4

                    Label {
                        text: qsTr("PRO RADIO")
                        color: "#f3f7f8"
                        font.pixelSize: 30
                        font.bold: true
                    }

                    Label {
                        text: qsTr("专业对讲机模拟与配置工具")
                        color: "#91a0a7"
                        font.pixelSize: 14
                    }
                }

                Rectangle {
                    width: 54
                    height: 54
                    radius: 27
                    color: "#173c2a"
                    border.color: "#48d487"
                    border.width: 1

                    Label {
                        anchors.centerIn: parent
                        text: "RAD"
                        color: "#65e49f"
                        font.bold: true
                        font.pixelSize: 15
                    }
                }
            }

            Label {
                width: parent.width
                text: qsTr("欢迎使用手持电台模拟控制台。您可以切换信道、调整射频参数、模拟发射状态并管理本机通信配置。")
                color: "#bdc6ca"
                wrapMode: Text.Wrap
                font.pixelSize: 14
            }

            RadioDisplay {
                width: parent.width

                onChannelSwipe: direction => {
                    if (direction > 0)
                        Radio.nextChannel()
                    else
                        Radio.previousChannel()
                }
            }

            RowLayout {
                width: parent.width
                spacing: 12

                ChannelButton {
                    Layout.fillWidth: true
                    direction: -1
                }

                PowerButton {
                    Layout.preferredWidth: 104
                }

                ChannelButton {
                    Layout.fillWidth: true
                    direction: 1
                }
            }

            PttButton {
                width: parent.width
                height: 92
            }

            Label {
                text: qsTr("快速入口")
                color: "#edf2f4"
                font.pixelSize: 18
                font.bold: true
            }

            Repeater {
                model: [
                    {
                        title: qsTr("电台控制"),
                        description: qsTr("音量、静噪、功率与 PTT 操作"),
                        badge: "01",
                        page: 1
                    },
                    {
                        title: qsTr("信道管理"),
                        description: qsTr("添加、编辑和删除通信信道"),
                        badge: "02",
                        page: 2
                    },
                    {
                        title: qsTr("设备设置"),
                        description: qsTr("按键音、背光、语言与开机密码"),
                        badge: "03",
                        page: 3
                    }
                ]

                delegate: Button {
                    id: quickEntryButton
                    required property var modelData

                    width: content.width
                    height: 82
                    flat: true

                    onClicked: root.navigateTo(modelData.page)

                    background: Rectangle {
                        radius: 16
                        color: quickEntryButton.down ? "#253139" : "#192126"
                        border.color: "#2d3a40"
                    }

                    contentItem: RowLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 14

                        Rectangle {
                            width: 44
                            height: 44
                            radius: 12
                            color: "#214c35"

                            Label {
                                anchors.centerIn: parent
                                text: modelData.badge
                                color: "#68df99"
                                font.bold: true
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 3

                            Label {
                                text: modelData.title
                                color: "#f1f5f6"
                                font.pixelSize: 16
                                font.bold: true
                            }

                            Label {
                                text: modelData.description
                                color: "#86959c"
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                            }
                        }

                        Label {
                            text: "›"
                            color: "#8fc6a6"
                            font.pixelSize: 30
                        }
                    }
                }
            }

            Button {
                id: enterRadioButton
                width: parent.width
                height: 54
                text: qsTr("进入电台控制")

                onClicked: root.navigateTo(1)

                background: Rectangle {
                    radius: 14
                    color: enterRadioButton.down ? "#39a66a" : "#48c77f"
                }

                contentItem: Text {
                    text: enterRadioButton.text
                    color: "#07130c"
                    font.bold: true
                    font.pixelSize: 16
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Label {
                width: parent.width
                text: qsTr("信道与设置将自动保存到本机 JSON 数据文件。")
                color: "#66747a"
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 12
            }
        }
    }
}