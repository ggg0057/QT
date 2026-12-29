#include "playerdiscovery.h"
#include<iostream>
#include <QQmlContext>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTimer>
#include <QDebug>
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    PlayerDiscovery discovery;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        "discovery", &discovery
        );

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection
        );
    engine.loadFromModule("MankalaLAN", "Main");
    return QGuiApplication::exec();
}
