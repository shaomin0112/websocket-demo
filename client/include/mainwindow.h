#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QAbstractSocket>

class WebSocketClient;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onConnectClicked();
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString &message);
    void onError(QAbstractSocket::SocketError error);

private:
    void appendLog(const QString &text);

    QLineEdit   *m_deviceNameEdit;
    QLineEdit   *m_serverAddressEdit;
    QPushButton *m_connectBtn;
    QLabel      *m_statusLabel;
    QTextEdit   *m_logView;
    WebSocketClient *m_webSocket;
};

#endif // MAINWINDOW_H
