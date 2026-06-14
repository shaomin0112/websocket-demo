#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "clientbackend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    ClientBackend backend;

    engine.rootContext()->setContextProperty("backend", &backend);

    engine.load(QUrl(QStringLiteral("qrc:/qml/client.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}