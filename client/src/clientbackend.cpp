#include "clientbackend.h"
#include "websocketclient.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>

// ────────────────────────────────────────────────────────────────────────────
//  Construction
// ────────────────────────────────────────────────────────────────────────────

ClientBackend::ClientBackend(QObject *parent)
    : QObject(parent)
    , m_webSocket(new WebSocketClient(this))
    , m_connected(false)
{
    m_statusText = QStringLiteral("状态: 未连接");
    m_serverUrl  = QStringLiteral("ws://localhost:8080/ws");

    connect(m_webSocket, &WebSocketClient::connected,
            this, &ClientBackend::onConnected);
    connect(m_webSocket, &WebSocketClient::disconnected,
            this, &ClientBackend::onDisconnected);
    connect(m_webSocket, &WebSocketClient::textMessageReceived,
            this, &ClientBackend::onTextMessageReceived);
    connect(m_webSocket, &WebSocketClient::error,
            this, &ClientBackend::onError);
}

ClientBackend::~ClientBackend()
{
    m_webSocket->close();
}

// ────────────────────────────────────────────────────────────────────────────
//  QML-accessible slots
// ────────────────────────────────────────────────────────────────────────────

void ClientBackend::connectToServer()
{
    if (m_webSocket->state() == WebSocketClient::Connected)
        return;

    if (m_deviceName.trimmed().isEmpty())
    {
        appendLog(QStringLiteral("错误: 请输入设备名"));
        return;
    }

    m_statusText = QStringLiteral("状态: 连接中...");
    emit statusTextChanged();

    QString url = m_serverUrl.trimmed();
    if (url.isEmpty())
        url = QStringLiteral("ws://localhost:8080/ws");

    m_webSocket->open(QUrl(url));
}

void ClientBackend::disconnectFromServer()
{
    m_webSocket->close();
}

// ────────────────────────────────────────────────────────────────────────────
//  WebSocket event handlers
// ────────────────────────────────────────────────────────────────────────────

void ClientBackend::onConnected()
{
    m_connected   = true;
    m_statusText  = QStringLiteral("状态: 已连接");
    emit connectedChanged();
    emit statusTextChanged();

    appendLog(QStringLiteral("已连接到服务器"));

    // Send registration message with device name
    QJsonObject msg;
    msg["type"]        = "register";
    msg["device_name"] = m_deviceName.trimmed();

    QJsonDocument doc(msg);
    m_webSocket->sendTextMessage(QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));

    appendLog(QString("发送注册信息 → 设备名: %1").arg(m_deviceName.trimmed()));
}

void ClientBackend::onDisconnected()
{
    m_connected   = false;
    m_statusText  = QStringLiteral("状态: 未连接");
    emit connectedChanged();
    emit statusTextChanged();

    appendLog(QStringLiteral("已断开连接"));
}

void ClientBackend::onTextMessageReceived(const QString &message)
{
    appendLog(QStringLiteral("收到消息: ") + message);

    const QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject())
        return;

    const QJsonObject obj = doc.object();
    const QString type    = obj["type"].toString();
    const QString devName = obj["device_name"].toString();

    if (type == "register")
    {
        appendLog(QString(">>> 设备 [%1] 已上线").arg(devName));
    }
    else if (type == "broadcast")
    {
        const QString content = obj["content"].toString();
        appendLog(QString(">>> [%1] %2").arg(devName, content));
    }
    else
    {
        appendLog(QString(">>> 未知消息类型: %1").arg(type));
    }
}

void ClientBackend::onError(QAbstractSocket::SocketError /*socketError*/)
{
    m_connected   = false;
    m_statusText  = QStringLiteral("状态: 连接失败");
    emit connectedChanged();
    emit statusTextChanged();

    appendLog(QStringLiteral("错误: ") + m_webSocket->errorString());
}

// ────────────────────────────────────────────────────────────────────────────
//  Property setters
// ────────────────────────────────────────────────────────────────────────────

void ClientBackend::setDeviceName(const QString &name)
{
    if (m_deviceName != name)
    {
        m_deviceName = name;
        emit deviceNameChanged();
    }
}

void ClientBackend::setServerUrl(const QString &url)
{
    if (m_serverUrl != url)
    {
        m_serverUrl = url;
        emit serverUrlChanged();
    }
}

// ────────────────────────────────────────────────────────────────────────────
//  Helpers
// ────────────────────────────────────────────────────────────────────────────

void ClientBackend::appendLog(const QString &text)
{
    const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
    m_logModel.append(QString("[%1] %2").arg(ts, text));
    emit logModelChanged();
}