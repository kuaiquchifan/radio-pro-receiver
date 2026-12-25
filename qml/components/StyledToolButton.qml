import QtQuick
import QtQuick.Controls
import RadioDemo.Backend 1.0

ToolButton {
    id: root

    font.pixelSize: 15
    font.bold: true

    background: Rectangle {
        radius: 10
        color: !root.enabled
            ? "#30383c"
            : root.down
                ? "#397653"
                : (root.hovered ? "#2f6046" : "#214c35")
        border.color: root.enabled ? "#65d994" : "#4a555b"
        border.width: 1
    }

    contentItem: Text {
        text: root.text
        font: root.font
        color: root.enabled ? "#dffbea" : "#738087"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}