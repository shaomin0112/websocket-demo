#include "mainwindow.h"
#include "websocketclient.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QDateTime>
#include <QAbstractSocket>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("WebSocket 客户端");
    resize(420, 360);

    auto *centralWidget = new QWidget(this);
    auto *mainLayout    = new QVBoxLayout(centralWidget);

    // ── Device name ──────────────────────────────────────────────
    auto *nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("设备名:", this));
    m_deviceNameEdit = new QLineEdit(this);
    m_deviceNameEdit->setPlaceholderText("请输入设备名（如: 传感器-A）");
    nameLayout->addWidget(m_deviceNameEdit);
    mainLayout->addLayout(nameLayout);

    // ── Server address ───────────────────────────────────────────
    auto *addrLayout = new QHBoxLayout();
    addrLayout->addWidget(new QLabel("服务器:", this));
    m_serverAddressEdit = new QLineEdit("ws://localhost:8080/ws", this);
    addrLayout->addWidget(m_serverAddressEdit);
    mainLayout->addLayout(addrLayout);

    // ── Connect / Disconnect button ──────────────────────────────
    m_connectBtn = new QPushButton("连接", this);
    mainLayout->addWidget(m_connectBtn);

    // ── Connection status ────────────────────────────────────────
    m_statusLabel = new QLabel("状态: 未连接", this);
    mainLayout->addWidget(m_statusLabel);

    // ── Message log ──────────────────────────────────────────────
    m_logView = new QTextEdit(this);
    m_logView->setReadOnly(true);
    mainLayout->addWidget(m_logView);

    setCentralWidget(centralWidget);

    // ── WebSocket setup (custom RFC 6455 client via QTcpSocket) ──
    m_webSocket = new WebSocketClient(this);

    connect(m_connectBtn, &QPushButton::clicked,
            this, &MainWindow::onConnectClicked);
    connect(m_webSocket, &WebSocketClient::connected,
            this, &MainWindow::onConnected);
    connect(m_webSocket, &WebSocketClient::disconnected,
            this, &MainWindow::onDisconnected);
    connect(m_webSocket, &WebSocketClient::textMessageReceived,
            this, &MainWindow::onTextMessageReceived);
    connect(m_webSocket, &WebSocketClient::error,
            this, &MainWindow::onError);
}

// ─────────────────────────────────────────────────────────────────

void MainWindow::onConnectClicked()
{
    // If already connected → disconnect
    if (m_webSocket->state() == WebSocketClient::Connected)
    {
        m_webSocket->close();
        return;
    }

    // Validate device name
    const QString deviceName = m_deviceNameEdit->text().trimmed();
    if (deviceName.isEmpty())
    {
        QMessageBox::warning(this, "警告", "请输入设备名");
        return;
    }

    m_statusLabel->setText("状态: 连接中...");
    m_connectBtn->setEnabled(false);

    QString url = m_serverAddressEdit->text().trimmed();
    if (url.isEmpty())
        url = "ws://localhost:8080/ws";

    m_webSocket->open(QUrl(url));
}

// ─────────────────────────────────────────────────────────────────

void MainWindow::onConnected()
{
    m_statusLabel->setText("状态: 已连接");
    m_connectBtn->setText("断开");
    m_connectBtn->setEnabled(true);

    appendLog("已连接到服务器");

    // Send registration message with device name
    QJsonObject msg;
    msg["type"]        = "register";
    msg["device_name"] = m_deviceNameEdit->text().trimmed();

    QJsonDocument doc(msg);
    m_webSocket->sendTextMessage(QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));

    appendLog(QString("发送注册信息 → 设备名: %1")
                  .arg(m_deviceNameEdit->text().trimmed()));
}

// ─────────────────────────────────────────────────────────────────

void MainWindow::onDisconnected()
{
    m_statusLabel->setText("状态: 未连接");
    m_connectBtn->setText("连接");
    m_connectBtn->setEnabled(true);

    appendLog("已断开连接");
}

// ─────────────────────────────────────────────────────────────────

void MainWindow::onTextMessageReceived(const QString &message)
{
    appendLog("收到消息: " + message);

    const QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject())
        return;

    const QJsonObject obj = doc.object();
    const QString type     = obj["type"].toString();
    const QString devName  = obj["device_name"].toString();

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

// ─────────────────────────────────────────────────────────────────

void MainWindow::onError(QAbstractSocket::SocketError /*error*/)
{
    m_statusLabel->setText("状态: 连接失败");
    m_connectBtn->setText("连接");
    m_connectBtn->setEnabled(true);

    appendLog("错误: " + m_webSocket->errorString());
}

// ─────────────────────────────────────────────────────────────────

void MainWindow::appendLog(const QString &text)
{
    const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
    m_logView->append(QString("[%1] %2").arg(ts, text));
}
