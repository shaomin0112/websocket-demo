#ifndef CLIENTBACKEND_H
#define CLIENTBACKEND_H

#include <QObject>
#include <QStringList>
#include <QUrl>
#include <QAbstractSocket>

class WebSocketClient;

class ClientBackend : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString statusText READ statusText NOTIFY statusTextChanged)
    Q_PROPERTY(QString deviceName READ deviceName WRITE setDeviceName NOTIFY deviceNameChanged)
    Q_PROPERTY(QString serverUrl READ serverUrl WRITE setServerUrl NOTIFY serverUrlChanged)
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QStringList logModel READ logModel NOTIFY logModelChanged)

public:
    explicit ClientBackend(QObject *parent = nullptr);
    ~ClientBackend() override;

    // ── QML-visible properties ──
    QString statusText() const { return m_statusText; }
    QString deviceName() const { return m_deviceName; }
    void setDeviceName(const QString &name);
    QString serverUrl() const { return m_serverUrl; }
    void setServerUrl(const QString &url);
    bool connected() const { return m_connected; }
    QStringList logModel() const { return m_logModel; }

    // For internal / main.cpp use
    void appendLog(const QString &text);

signals:
    void statusTextChanged();
    void deviceNameChanged();
    void serverUrlChanged();
    void connectedChanged();
    void logModelChanged();

public slots:
    void connectToServer();
    void disconnectFromServer();

private slots:
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString &message);
    void onError(QAbstractSocket::SocketError socketError);

private:
    WebSocketClient *m_webSocket;

    QString     m_statusText;
    QString     m_deviceName;
    QString     m_serverUrl;
    bool        m_connected;
    QStringList m_logModel;
};

#endif // CLIENTBACKEND_H