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

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: qsTr("信道管理")
                color: "#f1f5f7"
                font.pixelSize: 24
                font.bold: true
                Layout.fillWidth: true
            }

            StyledToolButton {
                id: addChannelButton
                text: qsTr("新增")
                highlighted: true

                onClicked: {
                    editor.editIndex = -1
                    editor.channelName = ""
                    editor.channelFrequency = 438.5000
                    editor.channelGroup = qsTr("常规组")
                    editor.channelPower = 5
                    editor.channelBandwidth = 12.5
                    editor.open()
                }
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: ChannelModel
            spacing: 10
            clip: true

            delegate: ItemDelegate {
                id: delegate

                required property int index
                required property string group
                required property string name
                required property double frequency
                required property int power
                required property double bandwidth

                width: ListView.view.width
                height: 100

                background: Rectangle {
                    radius: 14
                    color: delegate.index === Radio.channelIndex
                        ? "#294a39"
                        : "#1b2328"
                    border.color: delegate.index === Radio.channelIndex
                        ? "#65d994"
                        : "#303b42"
                }

                onClicked: Radio.selectChannel(index)

                contentItem: RowLayout {
                    ColumnLayout {
                        Layout.fillWidth: true

                        Label {
                            text: name
                            color: "#f1f5f7"
                            font.pixelSize: 18
                            font.bold: true
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }

                        Label {
                            text: frequency.toFixed(4) + " MHz  ·  " + group
                            color: "#aebbc1"
                        }

                        Label {
                            text: power + " W  ·  " + bandwidth + " kHz"
                            color: "#72c996"
                        }
                    }

                    StyledToolButton {
                        text: qsTr("编辑")

                        onClicked: {
                            editor.editIndex = index

                            const data = ChannelModel.channelData(index)
                            editor.channelName = data.name
                            editor.channelFrequency = data.frequency
                            editor.channelGroup = data.group
                            editor.channelPower = data.power
                            editor.channelBandwidth = data.bandwidth
                            editor.open()
                        }
                    }

                    StyledToolButton {
                        text: qsTr("删除")
                        enabled: ChannelModel.rowCount() > 1

                        onClicked: {
                            deleteDialog.deleteIndex = index
                            deleteDialog.channelName = name
                            deleteDialog.open()
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: editor

        property int editIndex: -1
        property string channelName: ""
        property double channelFrequency: 438.5
        property string channelGroup: ""
        property int channelPower: 5
        property double channelBandwidth: 12.5

        title: editIndex >= 0 ? qsTr("编辑信道") : qsTr("新增信道")
        modal: true
        anchors.centerIn: Overlay.overlay
        standardButtons: Dialog.Save | Dialog.Cancel
        width: Math.min(root.width - 32, 430)

        GridLayout {
            width: parent.width
            columns: 2
            columnSpacing: 12
            rowSpacing: 14

            Label {
                text: qsTr("名称")
            }

            TextField {
                id: nameField
                text: editor.channelName
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("频率 MHz")
            }

            TextField {
                id: frequencyField
                text: editor.channelFrequency.toFixed(4)
                inputMethodHints: Qt.ImhFormattedNumbersOnly
                validator: DoubleValidator {
                    bottom: 136
                    top: 520
                    decimals: 4
                }
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("分组")
            }

            ComboBox {
                id: groupBox
                model: [qsTr("常规组"), qsTr("应急组"), qsTr("车队组")]
                editable: true
                editText: editor.channelGroup
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("功率")
            }

            ComboBox {
                id: powerBox
                model: [1, 2, 3, 4, 5]
                currentIndex: Math.max(0, editor.channelPower - 1)
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("带宽 kHz")
            }

            ComboBox {
                id: bandwidthBox
                model: [12.5, 20.0, 25.0]
                currentIndex: {
                    const value = model.indexOf(editor.channelBandwidth)
                    return value >= 0 ? value : 0
                }
                Layout.fillWidth: true
            }
        }

        onAccepted: {
            const frequency = parseFloat(frequencyField.text)
            const bandwidth = parseFloat(bandwidthBox.currentText)
            const power = parseInt(powerBox.currentText)

            if (editIndex >= 0) {
                ChannelModel.updateChannel(
                    editIndex,
                    nameField.text,
                    frequency,
                    groupBox.editText,
                    power,
                    bandwidth
                )
            } else {
                ChannelModel.addChannel(
                    nameField.text,
                    frequency,
                    groupBox.editText,
                    power,
                    bandwidth
                )
            }
        }
    }

    Dialog {
        id: deleteDialog

        property int deleteIndex: -1
        property string channelName: ""

        title: qsTr("删除信道")
        modal: true
        anchors.centerIn: Overlay.overlay
        standardButtons: Dialog.Yes | Dialog.No

        Label {
            text: qsTr("确定删除信道 “%1” 吗？").arg(deleteDialog.channelName)
            wrapMode: Text.Wrap
            width: 300
        }

        onAccepted: {
            ChannelModel.removeChannel(deleteIndex)
        }
    }
}