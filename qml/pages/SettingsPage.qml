import QtCore
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RadioDemo.Backend 1.0

Page {
    id: root

    background: Rectangle {
        color: "#111518"
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: column.height + 32
        clip: true

        Column {
            id: column
            width: parent.width - 32
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 16
            spacing: 16

            Label {
                text: qsTr("基础设置")
                color: "#f1f5f7"
                font.pixelSize: 24
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: settings.height + 32
                radius: 16
                color: "#1b2328"

                GridLayout {
                    id: settings
                    width: parent.width - 32
                    anchors.centerIn: parent
                    columns: 2
                    columnSpacing: 16
                    rowSpacing: 20

                    Label {
                        text: qsTr("按键音")
                        color: "#edf2f4"
                    }

                    Switch {
                        checked: Radio.keySound
                        Layout.alignment: Qt.AlignRight

                        onToggled: Radio.keySound = checked
                    }

                    Label {
                        text: qsTr("背光")
                        color: "#edf2f4"
                    }

                    Slider {
                        from: 20
                        to: 100
                        stepSize: 5
                        value: Radio.brightness
                        Layout.fillWidth: true

                        onMoved: Radio.brightness = Math.round(value)
                    }

                    Label {
                        text: qsTr("语言")
                        color: "#edf2f4"
                    }

                    ComboBox {
                        id: languageBox
                        model: [qsTr("简体中文"), qsTr("English")]
                        currentIndex: Radio.language === "en_US" ? 1 : 0
                        Layout.fillWidth: true

                        onActivated: {
                            Radio.language =
                                currentIndex === 0 ? "zh_CN" : "en_US"
                            languageRestartDialog.open()
                        }
                    }

                    Label {
                        text: qsTr("开机密码")
                        color: "#edf2f4"
                    }

                    Button {
                        text: Radio.passwordEnabled
                            ? qsTr("修改密码")
                            : qsTr("设置密码")

                        Layout.fillWidth: true
                        onClicked: passwordEditorDialog.open()
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: statusColumn.height + 32
                radius: 16
                color: "#1b2328"

                Column {
                    id: statusColumn
                    width: parent.width - 32
                    anchors.centerIn: parent
                    spacing: 12

                    Label {
                        text: qsTr("设备状态")
                        color: "#f1f5f7"
                        font.pixelSize: 18
                        font.bold: true
                    }

                    RowLayout {
                        width: parent.width

                        Label {
                            text: qsTr("电量：%1%").arg(Radio.battery)
                            color: "#aebbc1"
                            Layout.fillWidth: true
                        }

                        Button {
                            text: Radio.battery >= 100 ? qsTr("已充满") : qsTr("充电")
                            enabled: Radio.battery < 100

                            onClicked: Radio.chargeBattery()
                        }
                    }

                    ProgressBar {
                        width: parent.width
                        from: 0
                        to: 100
                        value: Radio.battery
                    }

                    Label {
                        text: qsTr("温度：%1 ℃").arg(Radio.temperature)
                        color: Radio.temperature >= 60 ? "#ff766e" : "#aebbc1"
                    }

                    Label {
                        text: Radio.transmitting
                            ? qsTr("当前状态：发射中")
                            : qsTr("当前状态：接收中")
                        color: Radio.transmitting ? "#ff766e" : "#69d58d"
                    }
                }
            }

            Label {
                text: qsTr("设置和信道会自动保存到本机。")
                width: parent.width
                color: "#77868d"
                wrapMode: Text.Wrap
            }

            Label {
                text: qsTr("数据目录：%1")
                    .arg(StandardPaths.writableLocation(
                        StandardPaths.AppDataLocation
                    ))
                width: parent.width
                color: "#77868d"
                wrapMode: Text.Wrap
                font.pixelSize: 12
            }
        }
    }
    // 语言设置对话框
    Dialog {
        id: languageRestartDialog

        title: qsTr("语言设置")
        anchors.centerIn: Overlay.overlay
        modal: true
        width: Math.min(root.width - 32, 360)
        standardButtons: Dialog.Ok
        closePolicy: Dialog.CloseOnEscape

        Label {
            width: parent.width
            text: qsTr("语言设置已保存，请重新启动应用后生效。")
            wrapMode: Text.Wrap
        }
    }

    // 修改密码对话框
    Dialog {
        id: passwordEditorDialog

        title: Radio.passwordEnabled
            ? qsTr("修改开机密码")
            : qsTr("设置开机密码")

        anchors.centerIn: Overlay.overlay
        modal: true
        width: Math.min(root.width - 32, 400)

        ColumnLayout {
            width: parent.width
            spacing: 12

            TextField {
                id: currentPasswordField
                visible: Radio.passwordEnabled
                echoMode: TextInput.Password
                placeholderText: qsTr("当前密码")
                Layout.fillWidth: true
            }

            TextField {
                id: newPasswordField
                echoMode: TextInput.Password
                placeholderText: qsTr("新密码，至少 4 位")
                Layout.fillWidth: true
            }

            TextField {
                id: confirmPasswordField
                echoMode: TextInput.Password
                placeholderText: qsTr("确认新密码")
                Layout.fillWidth: true
            }

            Button {
                text: qsTr("保存密码")
                Layout.fillWidth: true

                onClicked: {
                    if (Radio.configureStartupPassword(
                        currentPasswordField.text,
                        newPasswordField.text,
                        confirmPasswordField.text
                    )) {
                        currentPasswordField.clear()
                        newPasswordField.clear()
                        confirmPasswordField.clear()
                        passwordEditorDialog.close()
                    }
                }
            }

            Button {
                visible: Radio.passwordEnabled
                text: qsTr("清除开机密码")
                Layout.fillWidth: true

                enabled: currentPasswordField.text.length > 0

                onClicked: {
                    if (Radio.clearStartupPassword(
                        currentPasswordField.text
                    )) {
                        currentPasswordField.clear()
                        newPasswordField.clear()
                        confirmPasswordField.clear()
                        passwordEditorDialog.close()
                    }
                }
            }
        }

        onOpened: {
            currentPasswordField.clear()
            newPasswordField.clear()
            confirmPasswordField.clear()

            if (Radio.passwordEnabled)
                currentPasswordField.forceActiveFocus()
            else
                newPasswordField.forceActiveFocus()
        }
    }

}