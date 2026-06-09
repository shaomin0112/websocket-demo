#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>

#include <mutex>
#include <unordered_set>

namespace crow { namespace websocket { class connection; } }

class ServerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ServerWindow(QWidget *parent = nullptr);
    ~ServerWindow() override = default;

    /// Called from crow's onopen handler (any thread).
    /// Thread-safe: posts a queued call to the UI thread.
    void notifyClientConnected();

    /// Called from crow's onclose handler (any thread).
    /// Thread-safe: posts a queued call to the UI thread.
    void notifyClientDisconnected();

    /// Called from crow's onmessage handler (any thread).
    /// Thread-safe: posts a queued call to the UI thread.
    void notifyMessageReceived(const QString &message);

    /// Log a message to the UI (thread-safe via QMetaObject::invokeMethod).
    void appendLog(const QString &text);

    /// The shared client set — crow handlers and send button both access this.
    std::unordered_set<crow::websocket::connection *> clients;
    std::mutex clients_mutex;

private slots:
    void onSendClicked();
    void handleClientConnected();
    void handleClientDisconnected();
    void handleMessageReceived(const QString &message);

private:
    void updateClientCount();

    QLabel      *m_statusLabel;
    QTextEdit   *m_logView;
    QLineEdit   *m_messageEdit;
    QPushButton *m_sendBtn;
};

#endif // SERVERWINDOW_H
