#include <crow.h>  // must be included before Qt headers to avoid macro conflicts

#include "serverwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QMessageBox>

// ────────────────────────────────────────────────────────────────────────────
//  Construction
// ────────────────────────────────────────────────────────────────────────────

ServerWindow::ServerWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("WebSocket 服务端");
    resize(480, 400);

    auto *mainLayout = new QVBoxLayout(this);

    // ── Status bar ──────────────────────────────────────────────
    m_statusLabel = new QLabel("状态: 等待启动 | 连接数: 0", this);
    m_statusLabel->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(m_statusLabel);

    // ── Message log ─────────────────────────────────────────────
    m_logView = new QTextEdit(this);
    m_logView->setReadOnly(true);
    mainLayout->addWidget(m_logView);

    // ── Input area ──────────────────────────────────────────────
    auto *inputLayout = new QHBoxLayout();
    m_messageEdit = new QLineEdit(this);
    m_messageEdit->setPlaceholderText("输入要广播的通知内容...");
    inputLayout->addWidget(m_messageEdit);

    m_sendBtn = new QPushButton("发送通知", this);
    inputLayout->addWidget(m_sendBtn);
    mainLayout->addLayout(inputLayout);

    // ── Signal wiring ───────────────────────────────────────────
    connect(m_sendBtn, &QPushButton::clicked,
            this, &ServerWindow::onSendClicked);
    connect(m_messageEdit, &QLineEdit::returnPressed,
            this, &ServerWindow::onSendClicked);
}

// ────────────────────────────────────────────────────────────────────────────
//  Thread-safe entry points (called from crow thread)
// ────────────────────────────────────────────────────────────────────────────

void ServerWindow::notifyClientConnected()
{
    QMetaObject::invokeMethod(this, "handleClientConnected", Qt::QueuedConnection);
}

void ServerWindow::notifyClientDisconnected()
{
    QMetaObject::invokeMethod(this, "handleClientDisconnected", Qt::QueuedConnection);
}

void ServerWindow::notifyMessageReceived(const QString &message)
{
    QMetaObject::invokeMethod(this, "handleMessageReceived",
                              Qt::QueuedConnection,
                              Q_ARG(QString, message));
}

// ────────────────────────────────────────────────────────────────────────────
//  UI thread slots
// ────────────────────────────────────────────────────────────────────────────

void ServerWindow::handleClientConnected()
{
    updateClientCount();
    appendLog("新客户端已连接");
}

void ServerWindow::handleClientDisconnected()
{
    updateClientCount();
    appendLog("客户端已断开连接");
}

void ServerWindow::handleMessageReceived(const QString &message)
{
    appendLog("收到消息: " + message);
}

// ────────────────────────────────────────────────────────────────────────────
//  Send notification
// ────────────────────────────────────────────────────────────────────────────

void ServerWindow::onSendClicked()
{
    const QString content = m_messageEdit->text().trimmed();
    if (content.isEmpty())
    {
        QMessageBox::warning(this, "警告", "请输入通知内容");
        return;
    }

    QJsonObject msg;
    msg["type"]    = "notification";
    msg["content"] = content;

    QJsonDocument doc(msg);
    const std::string payload = doc.toJson(QJsonDocument::Compact).toStdString();

    std::lock_guard<std::mutex> lock(clients_mutex);
    for (auto *conn : clients)
    {
        conn->send_text(payload);
    }

    appendLog(QString("已发送通知 -> %1 个客户端: %2")
                  .arg(clients.size()).arg(content));
    m_messageEdit->clear();
}

// ────────────────────────────────────────────────────────────────────────────
//  Helpers
// ────────────────────────────────────────────────────────────────────────────

void ServerWindow::appendLog(const QString &text)
{
    const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
    m_logView->append(QString("[%1] %2").arg(ts, text));
}

void ServerWindow::updateClientCount()
{
    std::lock_guard<std::mutex> lock(clients_mutex);
    m_statusLabel->setText(
        QString("状态: 运行中 | 连接数: %1").arg(clients.size()));
}
