#include <crow.h>  // must be included before Qt headers to avoid macro conflicts

#include "serverbackend.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>

// ────────────────────────────────────────────────────────────────────────────
//  Construction
// ────────────────────────────────────────────────────────────────────────────

ServerBackend::ServerBackend(QObject *parent)
    : QObject(parent)
{
    m_statusText = QStringLiteral("状态: 已启动 | 连接数: 0");
}

// ────────────────────────────────────────────────────────────────────────────
//  Called from crow thread (any thread)
// ────────────────────────────────────────────────────────────────────────────

void ServerBackend::addClient(crow::websocket::connection *conn)
{
    std::lock_guard<std::mutex> lock(m_clientsMutex);
    m_clients.insert(conn);
}

void ServerBackend::removeClient(crow::websocket::connection *conn)
{
    std::lock_guard<std::mutex> lock(m_clientsMutex);
    m_clients.erase(conn);
}

void ServerBackend::broadcastMessage(const std::string &data)
{
    std::lock_guard<std::mutex> lock(m_clientsMutex);
    for (auto *conn : m_clients)
    {
        conn->send_text(data);
    }
}

// ────────────────────────────────────────────────────────────────────────────
//  Thread-safe entry points (called from crow thread)
// ────────────────────────────────────────────────────────────────────────────

void ServerBackend::notifyClientConnected()
{
    QMetaObject::invokeMethod(this, [this]() {
        updateStatus();
        appendLog(QStringLiteral("新客户端已连接"));
    }, Qt::QueuedConnection);
}

void ServerBackend::notifyClientDisconnected()
{
    QMetaObject::invokeMethod(this, [this]() {
        updateStatus();
        appendLog(QStringLiteral("客户端已断开连接"));
    }, Qt::QueuedConnection);
}

void ServerBackend::notifyMessageReceived(const QString &message)
{
    QMetaObject::invokeMethod(this, [this, message]() {
        appendLog(QStringLiteral("收到消息: ") + message);
    }, Qt::QueuedConnection);
}

// ────────────────────────────────────────────────────────────────────────────
//  QML-accessible slots
// ────────────────────────────────────────────────────────────────────────────

void ServerBackend::sendNotification()
{
    const QString content = m_notificationText.trimmed();
    if (content.isEmpty())
        return;

    QJsonObject msg;
    msg["type"]    = "notification";
    msg["content"] = content;

    QJsonDocument doc(msg);
    const std::string payload = doc.toJson(QJsonDocument::Compact).toStdString();

    {
        std::lock_guard<std::mutex> lock(m_clientsMutex);
        for (auto *conn : m_clients)
        {
            conn->send_text(payload);
        }
        appendLog(QString("已发送通知 -> %1 个客户端: %2")
                      .arg(m_clients.size()).arg(content));
    }

    m_notificationText.clear();
    emit notificationTextChanged();
}

// ────────────────────────────────────────────────────────────────────────────
//  Property setters
// ────────────────────────────────────────────────────────────────────────────

void ServerBackend::setNotificationText(const QString &text)
{
    if (m_notificationText != text)
    {
        m_notificationText = text;
        emit notificationTextChanged();
    }
}

// ────────────────────────────────────────────────────────────────────────────
//  Helpers
// ────────────────────────────────────────────────────────────────────────────

void ServerBackend::appendLog(const QString &text)
{
    const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
    m_logModel.append(QString("[%1] %2").arg(ts, text));
    emit logModelChanged();
}

void ServerBackend::updateStatus()
{
    std::lock_guard<std::mutex> lock(m_clientsMutex);
    m_statusText = QString("状态: 运行中 | 连接数: %1").arg(m_clients.size());
    emit statusTextChanged();
}