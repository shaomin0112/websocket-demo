#ifndef SERVERBACKEND_H
#define SERVERBACKEND_H

#include <QObject>
#include <QStringList>
#include <mutex>
#include <unordered_set>
#include <string>

namespace crow { namespace websocket { class connection; } }

class ServerBackend : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString statusText READ statusText NOTIFY statusTextChanged)
    Q_PROPERTY(QStringList logModel READ logModel NOTIFY logModelChanged)
    Q_PROPERTY(QString notificationText READ notificationText WRITE setNotificationText NOTIFY notificationTextChanged)

public:
    explicit ServerBackend(QObject *parent = nullptr);
    ~ServerBackend() override = default;

    // ── Called from crow thread (any thread) ──
    void addClient(crow::websocket::connection *conn);
    void removeClient(crow::websocket::connection *conn);
    void broadcastMessage(const std::string &data);

    // ── Thread-safe notifiers (called from crow callbacks) ──
    void notifyClientConnected();
    void notifyClientDisconnected();
    void notifyMessageReceived(const QString &message);

    // ── QML-visible properties ──
    QString statusText() const { return m_statusText; }
    QStringList logModel() const { return m_logModel; }
    QString notificationText() const { return m_notificationText; }
    void setNotificationText(const QString &text);

    // ── Logging (also used from main.cpp) ──
    void appendLog(const QString &text);

signals:
    void statusTextChanged();
    void logModelChanged();
    void notificationTextChanged();

public slots:
    void sendNotification();

private:
    void updateStatus();

    std::unordered_set<crow::websocket::connection *> m_clients;
    std::mutex m_clientsMutex;

    QString     m_statusText;
    QStringList m_logModel;
    QString     m_notificationText;
};

#endif // SERVERBACKEND_H