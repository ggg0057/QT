import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window
    width: 1000
    height: 1000
    visible: true
    color:yellow
    title: qsTr("Mankala LAN Play")
    Column{
        id: mainColumn
        width: 400
        anchors.centerIn: parent
        spacing: 20
        Text{
            text: "Mankala LAN Play"
            font.pixelSize: 32
            font.bold: true
            color: "#263238"

            anchors.horizontalCenter: parent.horizontalCenter
        }
        Row {
            spacing: 10

            Text {
                text: "name："
                font.pixelSize: 18
                anchors.verticalCenter: parent.verticalCenter
            }

            TextField {
                id: playerName

                width: 280
                height: 40
                text:"tao yu"
                placeholderText: "username"
            }
        }
        Row {
            spacing: 20

            Button {
                width: 190
                height: 45
                text: "create room"
                enabled: playerName.text.length>0
            }

            Button {
                width: 190
                height: 45
                text: "search player"
            }
        }

    }
    
}
