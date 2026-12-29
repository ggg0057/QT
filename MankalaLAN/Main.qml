import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window
    width: 1000
    height: 1000
    visible: true
    color:"yellow"
    title: qsTr("Mankala LAN Play")
    Timer {
        id: searchTimer
        interval: 500
        repeat: true
        running: false

        property int dots: 0

        onTriggered: {
            dots = dots % 3 + 1
            statusText.text = "Searching" + ".".repeat(dots)
        }
    }
    Timer {
        id: discoveryTimer

        interval: 1000
        repeat: true
        running: false

        onTriggered: {
            if (roomModel.count < 5) {
                roomModel.append({
                    playerName: "Player" + (roomModel.count + 1)
                })
            }
            if (roomModel.count == 5) {
                discoveryTimer.stop()
                searchTimer.stop()
                statusText.text = "Found " + roomModel.count + " players"
            }
        }
    }
    ListModel{
    id:roomModel


    }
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
                text: searchTimer.running ? "Cancel" : "Search player"

                onClicked: {
                    if (searchTimer.running) {
                        // 取消搜索
                        searchTimer.stop()
                        discoveryTimer.stop()

                        statusText.text = "wait"
                    } else {
                        // 开始搜索
                        roomModel.clear()

                        searchTimer.dots = 0
                        statusText.text = "Searching"

                        searchTimer.start()
                        discoveryTimer.start()
                    }
                }
            }
        }
        Text{

                text: "room list"
                font.pixelSize: 20
                font.bold: true
    }
        Rectangle{
            width: 400
            height:200
            color:"white"
            radius:10
            border.color:"gray"
            border.width:1
            ListView {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10
                clip: true
                model:roomModel
                delegate:Row{
                    required property string playerName
                    spacing:20
                Text{
                    width:250
                    text:playerName
                    font.pixelSize:18
                    anchors.verticalCenter:parent.verticalCenter
                }
                Button{
                    text:"join"
                    onClicked: {
                        searchTimer.stop()
                        discoveryTimer.stop()

                        statusText.text = "play game with " + playerName
                    }

                }

                }
            }
        }
        Row {
            spacing: 10

            BusyIndicator {
                width: 30
                height: 30

                running: searchTimer.running
                visible: running
            }

            Text {
                id: statusText
                text: "wait"
                font.pixelSize: 16
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Button {
            text: "return"
        }
    }
}
