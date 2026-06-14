#include <crow.h>  // must be included before Qt headers to avoid macro conflicts

#include "serverbackend.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <thread>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    ServerBackend backend;

    // Expose backend to QML
    engine.rootContext()->setContextProperty("backend", &backend);

    engine.load(QUrl(QStringLiteral("qrc:/qml/server.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    // ── Crow WebSocket server ────────────────────────────────────────
    crow::SimpleApp crowApp;

    CROW_WEBSOCKET_ROUTE(crowApp, "/ws")
        .onopen([&](crow::websocket::connection &conn) {
            backend.addClient(&conn);
            backend.notifyClientConnected();
        })
        .onmessage([&](crow::websocket::connection & /*conn*/,
                       const std::string &data, bool /*is_binary*/) {
            backend.notifyMessageReceived(QString::fromStdString(data));
            backend.broadcastMessage(data);
        })
        .onclose([&](crow::websocket::connection &conn,
                     const std::string & /*reason*/, uint16_t) {
            backend.removeClient(&conn);
            backend.notifyClientDisconnected();
        });

    // Run crow server in a background thread
    std::thread serverThread([&]() {
        crowApp.port(8080).multithreaded().run();
    });
    serverThread.detach();

    backend.appendLog("服务已启动，监听端口 8080，WebSocket 端点: /ws");

    int ret = app.exec();

    crowApp.stop();
    return ret;
}