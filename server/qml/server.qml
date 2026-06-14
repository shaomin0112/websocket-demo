import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    title: "WebSocket 服务端"
    width: 480
    height: 420
    visible: true

    // ── Background color ────────────────────────────────────────────────
    color: "#f5f5f5"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        // ── Status bar ──────────────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: 32
            radius: 4
            color: "#e3f2fd"
            border.color: "#90caf9"

            Text {
                anchors.centerIn: parent
                text: backend.statusText
                font.pixelSize: 13
                font.bold: true
                color: "#1565c0"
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

        // ── Input area ──────────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: messageEdit
                Layout.fillWidth: true
                placeholderText: "输入要广播的通知内容..."
                text: backend.notificationText

                onTextChanged: backend.notificationText = text

                Keys.onReturnPressed: backend.sendNotification()
            }

            Button {
                text: "发送通知"
                onClicked: backend.sendNotification()
            }
        }
    }
}