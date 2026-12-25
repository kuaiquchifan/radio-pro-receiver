import QtQuick
import QtQuick.Controls
import QtMultimedia
import RadioDemo.Backend 1.0

Button {
    id: root
    SoundEffect {
        id: keySound
        source: "qrc:/sounds/key-click.wav"
        volume: 0.35
    }
    implicitHeight: 56
    text: Radio.power + " W"

    onClicked: {
        if (Radio.keySound)
            keySound.play()
            
        Radio.power = Radio.power >= 5 ? 1 : Radio.power + 1
    }

    background: Rectangle {
        radius: 14
        color: root.down ? "#2d4739" : "#20352a"
        border.color: "#4ba86f"
    }

    contentItem: Text {
        text: root.text
        color: "#75e6a6"
        font.bold: true
        font.pixelSize: 16
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}