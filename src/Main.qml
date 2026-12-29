import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: window
    required property bool udpOk
    required property bool tcpOk
    required property string qtVersion
    title: "Qt Network Lab"
    width: 520
    height: 345
    minimumWidth: 460
    minimumHeight: 320
    color: "#f2f6fa"
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 26
        spacing: 12
        Label { text: "Qt Network Lab"; font.pixelSize: 26; font.bold: true; color: "#112e48" }
        Label { text: "Qt " + window.qtVersion + "   /   UCRT64   /   127.0.0.1"; color: "#526881" }
        Repeater {
            model: [
                {name: "Qt Quick + QML", ok: true},
                {name: "UDP 本机收发", ok: window.udpOk},
                {name: "TCP 双向通信", ok: window.tcpOk}
            ]
            delegate: Rectangle {
                required property var modelData
                Layout.fillWidth: true
                Layout.preferredHeight: 45
                radius: 8
                color: "white"
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    Label { text: modelData.name; color: "#17334f"; Layout.fillWidth: true; font.pixelSize: 15 }
                    Label { text: modelData.ok ? "通过" : "失败"; font.bold: true; color: modelData.ok ? "#007458" : "#ac2932" }
                }
            }
        }
        Label { text: "仅测试本机回环通信，未连接其他设备。"; color: "#526881" }
    }
}
