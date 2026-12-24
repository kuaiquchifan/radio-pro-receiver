import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0
import "qml/pages"

ApplicationWindow {
    id: window
    width: 520
    height: 820
    minimumWidth: 420
    minimumHeight: 700
    visible: true
    title: qsTr("专业对讲机模拟器")

    color: "#111518"

    property bool unlocked: !Radio.passwordEnabled
    property int failedAttempts: 0

    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        enabled: window.unlocked
        opacity: window.unlocked ? 1.0 : 0.0
        
        Behavior on opacity {
            NumberAnimation { duration: 120 }
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 54
            color: "#1b2328"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 14

                Label {
                    text: qsTr("PRO RADIO")
                    color: "#f1f5f7"
                    font.bold: true
                    font.pixelSize: 19
                    Layout.fillWidth: true
                }

                Label {
                    text: Radio.transmitting
                        ? qsTr("发射")
                        : qsTr("待机")
                    color: Radio.transmitting ? "#ff625c" : "#69d58d"
                    font.bold: true
                }
            }
        }

        StackLayout {
            id: pageStack
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: navigation.currentIndex
            HomePage {
                onNavigateTo: pageIndex => {
                    navigation.currentIndex = pageIndex
                }
            }

            RadioPage {
            }

            ChannelsPage {
            }

            SettingsPage {
            }
        }

        TabBar {
            id: navigation
            Layout.fillWidth: true
            Layout.preferredHeight: 64
            currentIndex: 0

            background: Rectangle {
                color: "#1b2328"

                Rectangle {
                    anchors.top: parent.top
                    width: parent.width
                    height: 1
                    color: "#2d3a40"
                }
            }

            Repeater {
                model: [
                    qsTr("首页"),
                    qsTr("电台"),
                    qsTr("信道"),
                    qsTr("设置")
                ]

                delegate: TabButton {
                    required property string modelData
                    required property int index

                    text: modelData
                    width: navigation.width / 4

                    topPadding: 10
                    bottomPadding: 3

                    contentItem: Text {
                        text: parent.text
                        color: parent.checked ? "#68df99" : "#91a0a7"
                        font.pixelSize: 16
                        font.bold: parent.checked
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    background: Rectangle {
                        color: parent.down ? "#253139" : "transparent"

                        Rectangle {
                            anchors.bottom: parent.bottom
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: parent.checked ? 28 : 0
                            height: 3
                            radius: 1.5
                            color: "#48c77f"

                            Behavior on width {
                                NumberAnimation {
                                    duration: 150
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        if (Radio.passwordEnabled)
            loginDialog.open()
    }

    onActiveChanged: {
        if (!active)
            Radio.setPttPressed(false)
    }

    Component.onDestruction: Radio.setPttPressed(false)

    Connections {
        target: Radio

        function onWarningMessage(message) {
            warningDialog.text = message
            warningDialog.open()
        }
    }
    // 登录对话框
    Dialog {
        id: loginDialog

        modal: true
        closePolicy: Dialog.NoAutoClose
        anchors.centerIn: Overlay.overlay
        width: Math.min(window.width - 32, 380)
        title: qsTr("设备锁定")

        ColumnLayout {
            width: parent.width
            spacing: 12

            Label {
                text: qsTr("请输入开机密码")
                Layout.fillWidth: true
            }

            TextField {
                id: passwordInput
                echoMode: TextInput.Password
                placeholderText: qsTr("密码")
                Layout.fillWidth: true

                onAccepted: unlockButton.clicked()
            }

            Label {
                id: loginError
                visible: false
                text: qsTr("密码错误")
                color: "#ff817b"
                Layout.fillWidth: true
            }

            Button {
                id: unlockButton
                text: qsTr("解锁")
                Layout.fillWidth: true

                onClicked: {
                    if (Radio.verifyStartupPassword(passwordInput.text)) {
                        window.unlocked = true
                        window.failedAttempts = 0
                        loginDialog.close()
                        passwordInput.clear()
                    } else {
                        ++window.failedAttempts
                        loginError.visible = true
                        loginError.text =
                            qsTr("密码错误，失败次数：%1")
                                .arg(window.failedAttempts)

                        passwordInput.clear()
                        passwordInput.forceActiveFocus()
                    }
                }
            }
        }

        onOpened: passwordInput.forceActiveFocus()
    }
    // 警告对话框
    Dialog {
        id: warningDialog

        property alias text: warningLabel.text

        anchors.centerIn: parent
        modal: true
        title: qsTr("提示")
        standardButtons: Dialog.Ok

        Label {
            id: warningLabel
            wrapMode: Text.Wrap
            width: 300
        }
    }
}