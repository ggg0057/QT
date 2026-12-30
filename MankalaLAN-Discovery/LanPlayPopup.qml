// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Basic as Basic

Popup {
    id: panel
    property bool dark: false
    property bool searching: false
    property string errorMessage: ""
    property string status: "Ready to search"
    readonly property color success: dark ? "#99e8ac" : "#18643b"
    readonly property string result: players.count === 1 ? "1 player found" : players.count + " players found"
    readonly property color ink: dark ? "#f7eada" : "#42291f"
    readonly property color accent: dark ? "#ffd070" : "#90462e"
    readonly property color paper: dark ? "#39271f" : "#fffbf4"
    parent: Overlay.overlay
    anchors.centerIn: parent
    width: Math.min(480, parent.width - 24)
    height: Math.min(488, parent.height - 24)
    padding: 24
    modal: true
    background: Rectangle { color: panel.dark ? "#281b16" : "#f4e5cc"; radius: 22 }
    onClosed: {
        if (searching) cancelSearch()
    }
    function cancelSearch() {
        searching = false
        lanDiscovery.stopSearch()
        status = "Search cancelled"
    }
    ListModel { id: players }
    Connections {
        target: lanDiscovery
        function onPlayerFound(name, ip, port, sent) {
            if (panel.searching) {
                players.append({
                    nickname: name,
                    ipAddress: ip,
                    portNumber: port,
                    replySent: sent
                })
            }

        }
        function onSearchError(message) { panel.errorMessage = message }
        function onSearchFinished() {
            if (!panel.searching) return
            panel.searching = false
            panel.status = players.count ? panel.result : "No players found. Try again."
        }
    }
    contentItem: ColumnLayout {
        spacing: 12
        RowLayout {
            Text { text: "LAN Discovery"; font.bold: true; font.pixelSize: 26; color: panel.ink; Layout.fillWidth: true }
            ToolButton { text: "Close"; onClicked: panel.close() }
        }
        Text {
            text: "Start a search on both devices on the same Wi-Fi."
            color: panel.ink
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
        Text { text: "Player name"; color: panel.accent; font.bold: true }
        RowLayout {
            spacing: 10
            Basic.TextField {
                id: nickname
                text: "Taoyu"
                maximumLength: 32
                validator: RegularExpressionValidator { regularExpression: /[^:]{0,32}/ }
                readOnly: panel.searching
                Layout.fillWidth: true
                Layout.minimumWidth: 50
                Layout.preferredHeight: 42
                color: panel.ink
                leftPadding: 12
                background: Rectangle { radius: 9; color: panel.paper; border.color: panel.accent }
            }
            Basic.Button {
                id: action
                text: panel.searching ? "Cancel" : "Search"
                enabled: panel.searching || nickname.text.trim().length > 0
                Layout.preferredHeight: 42
                Layout.preferredWidth: 112
                contentItem: Text {
                    text: action.text; font.bold: true; color: "#382318"
                    horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle { radius: 10; color: action.down ? "#edb445" : action.enabled ? "#fff176" : "#bdb6ab" }
                onClicked: {
                    if (panel.searching) { panel.cancelSearch(); return }
                    players.clear()
                    panel.errorMessage = ""
                    panel.searching = true
                    lanDiscovery.startSearch(nickname.text.trim())
                }
            }
        }
        Text { text: "Nearby players"; font.bold: true; color: panel.accent }
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 14
            color: panel.paper
            border.width: players.count ? 2 : 0
            border.color: panel.success
            Text {
                anchors.centerIn: parent
                visible: players.count === 0
                text: panel.searching ? "Listening for players..." : "No players in the list"
                color: panel.ink
            }
            ListView {
                anchors.fill: parent
                anchors.margins: 10
                clip: true
                model: players
                ScrollBar.vertical: ScrollBar {}
                delegate: RowLayout {
                    required property string nickname
                    required property string ipAddress
                    required property int portNumber
                    required property bool replySent


                    width: ListView.view.width - 12
                    height: Math.max(56, implicitHeight)
                    spacing: 12
                    Rectangle {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        radius: 17
                        color: "#a05a40"
                        Text {
                            anchors.centerIn: parent
                            text: nickname.charAt(0).toUpperCase()
                            color: "white"
                            font.bold: true
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.minimumWidth: 0
                        spacing: 3
                        Text {
                            Layout.fillWidth: true
                            text: nickname
                            textFormat: Text.PlainText
                            color: panel.ink
                            font.bold: true
                            elide: Text.ElideRight
                        }
                        Text {
                            Layout.fillWidth: true
                            text: ipAddress + ":" + portNumber
                            color: panel.accent
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                    }
                    Text {
                        text: replySent ? "Reply sent" : "Reply failed"
                        font.bold: true
                        color: replySent ? panel.success : panel.accent
                    }
                }
            }
        }
        RowLayout {
            BusyIndicator { running: panel.searching; visible: running; Layout.preferredWidth: 24; Layout.preferredHeight: 24 }
            Text {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                color: players.count && !panel.errorMessage ? panel.success : panel.ink
                font.bold: players.count > 0
                text: panel.errorMessage || (!panel.searching ? panel.status
                      : players.count ? panel.result + " - still searching..." : "Searching for 10 seconds...")
            }
            Text { text: "UDP 45454"; color: panel.accent; font.pixelSize: 12 }
        }
    }
}
