#include "websocketclient.h"

WebSocketClient::WebSocketClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QWebSocket(QString(), QWebSocketProtocol::VersionLatest, this))
    , m_state(Unconnected)
{
    connect(m_socket, &QWebSocket::connected,
            this, &WebSocketClient::onConnected);
    connect(m_socket, &QWebSocket::disconnected,
            this, &WebSocketClient::onDisconnected);
    connect(m_socket, &QWebSocket::textMessageReceived,
            this, &WebSocketClient::onTextMessageReceived);
    connect(m_socket, &QWebSocket::errorOccurred,
            this, &WebSocketClient::onError);
}

WebSocketClient::~WebSocketClient()
{
    close();
}

// ────────────────────────────────────────────────────────────────────────────
//  Public API
// ────────────────────────────────────────────────────────────────────────────

void WebSocketClient::open(const QUrl &url)
{
    if (m_state == Connected || m_state == Connecting)
        return;

    m_state        = Connecting;
    m_errorString.clear();

    m_socket->open(url);
}

void WebSocketClient::close()
{
    m_socket->close();
    m_state = Unconnected;
}

void WebSocketClient::sendTextMessage(const QString &message)
{
    if (m_state != Connected)
        return;

    m_socket->sendTextMessage(message);
}

// ────────────────────────────────────────────────────────────────────────────
//  QWebSocket event handlers
// ────────────────────────────────────────────────────────────────────────────

void WebSocketClient::onConnected()
{
    m_state = Connected;
    emit connected();
}

void WebSocketClient::onDisconnected()
{
    m_state = Unconnected;
    emit disconnected();
}

void WebSocketClient::onTextMessageReceived(const QString &message)
{
    emit textMessageReceived(message);
}

void WebSocketClient::onError(QAbstractSocket::SocketError socketError)
{
    m_errorString = m_socket->errorString();
    m_state       = Unconnected;
    emit error(socketError);
}
