#include <crow.h>  // must be included before Qt headers to avoid macro conflicts

#include "serverwindow.h"

#include <QApplication>
#include <thread>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    ServerWindow window;
    window.show();

    crow::SimpleApp crowApp;

    CROW_WEBSOCKET_ROUTE(crowApp, "/ws")
        .onopen([&](crow::websocket::connection &conn) {
            {
                std::lock_guard<std::mutex> lock(window.clients_mutex);
                window.clients.insert(&conn);
            }
            window.notifyClientConnected();
        })
        .onmessage([&](crow::websocket::connection & /*conn*/,
                       const std::string &data, bool /*is_binary*/) {
            window.notifyMessageReceived(QString::fromStdString(data));

            // Broadcast to all connected clients
            std::lock_guard<std::mutex> lock(window.clients_mutex);
            for (auto *user : window.clients)
            {
                user->send_text(data);
            }
        })
        .onclose([&](crow::websocket::connection &conn,
                     const std::string & /*reason*/, uint16_t) {
            {
                std::lock_guard<std::mutex> lock(window.clients_mutex);
                window.clients.erase(&conn);
            }
            window.notifyClientDisconnected();
        });

    // Run crow server in a background thread
    std::thread serverThread([&]() {
        crowApp.port(8080).multithreaded().run();
    });
    serverThread.detach();

    window.appendLog("服务已启动，监听端口 8080，WebSocket 端点: /ws");

    int ret = app.exec();

    crowApp.stop();
    return ret;
}
