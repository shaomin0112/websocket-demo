#ifndef WEBSOCKETCLIENT_H
#define WEBSOCKETCLIENT_H

#include <QObject>
#include <QWebSocket>
#include <QUrl>

/**
 * @brief WebSocket client wrapper based on QWebSocket.
 *
 * Uses the Qt WebSockets module instead of a hand-rolled RFC 6455
 * implementation on top of QTcpSocket.
 */
class WebSocketClient : public QObject
{
    Q_OBJECT

public:
    enum State
    {
        Unconnected = 0,
        Connecting,
        Connected
    };

    explicit WebSocketClient(QObject *parent = nullptr);
    ~WebSocketClient() override;

    void open(const QUrl &url);
    void close();
    void sendTextMessage(const QString &message);

    State state() const { return m_state; }
    QString errorString() const { return m_errorString; }

signals:
    void connected();
    void disconnected();
    void textMessageReceived(const QString &message);
    void error(QAbstractSocket::SocketError socketError);

private slots:
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString &message);
    void onError(QAbstractSocket::SocketError socketError);

private:
    QWebSocket *m_socket;
    State       m_state;
    QString     m_errorString;
};

#endif // WEBSOCKETCLIENT_H
