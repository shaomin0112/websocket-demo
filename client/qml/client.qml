import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    title: "WebSocket 客户端"
    width: 440
    height: 400
    visible: true

    // ── Background color ────────────────────────────────────────────────
    color: "#f5f5f5"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        // ── Device name ────────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label {
                text: "设备名:"
                Layout.preferredWidth: 50
                font.pixelSize: 13
            }

            TextField {
                id: deviceNameEdit
                Layout.fillWidth: true
                placeholderText: "请输入设备名（如: 传感器-A）"
                text: backend.deviceName

                onTextChanged: backend.deviceName = text
            }
        }

        // ── Server address ─────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label {
                text: "服务器:"
                Layout.preferredWidth: 50
                font.pixelSize: 13
            }

            TextField {
                id: serverUrlEdit
                Layout.fillWidth: true
                text: backend.serverUrl

                onTextChanged: backend.serverUrl = text
            }
        }

        // ── Connect / Disconnect button ────────────────────────────────
        Button {
            id: connectBtn
            Layout.fillWidth: true
            text: backend.connected ? "断开" : "连接"

            onClicked: {
                if (backend.connected) {
                    backend.disconnectFromServer()
                } else {
                    backend.connectToServer()
                }
            }
        }

        // ── Connection status ──────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: 28
            radius: 4
            color: backend.connected ? "#e8f5e9" : "#fce4ec"
            border.color: backend.connected ? "#a5d6a7" : "#ef9a9a"

            Text {
                anchors.centerIn: parent
                text: backend.statusText
                font.pixelSize: 12
                font.bold: true
                color: backend.connected ? "#2e7d32" : "#c62828"
            }
        }

        // ── Log view ────────────────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 4
            border.color: "#bdbdbd"
            color: "#ffffff"

            ListView {
                id: logView
                anchors.fill: parent
                anchors.margins: 4
                clip: true
                spacing: 2
                model: backend.logModel

                delegate: Text {
                    text: modelData
                    font.pixelSize: 12
                    color: "#333333"
                    width: logView.width - 8
                    wrapMode: Text.Wrap
                }

                // Auto-scroll to bottom on new log entries
                onCountChanged: logView.positionViewAtEnd()

                // Ensure scrolling to end also on initial display
                Component.onCompleted: logView.positionViewAtEnd()
            }
        }
    }
}