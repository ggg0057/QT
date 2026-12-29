#include "playerdiscovery.h"
#include <QUdpSocket>
#include <QNetworkDatagram>
#include <QHostAddress>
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
    QUdpSocket receiver;
    QUdpSocket sender;
    if(!receiver.bind(QHostAddress::LocalHost,0)){//local
        qWarning()<<receiver.errorString();
        return 1;
    }

    QObject::connect(&receiver,&QUdpSocket::readyRead,&app,[&receiver](){
        while(receiver.hasPendingDatagrams()){
            QNetworkDatagram packet=receiver.receiveDatagram();
                    qDebug() << "Received:" << packet.data();
        }
    });
    qint64 n = sender.writeDatagram("Taoyu",QHostAddress::LocalHost,receiver.localPort()
        );                          //writeDatagram(消息内容, 目标IP, 目标端口);
    if (n < 0) {
        qWarning() << sender.errorString();
    } else {
        qDebug() << "Sent bytes:" << n;
    }

    return QGuiApplication::exec();
}
