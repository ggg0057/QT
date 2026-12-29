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
    constexpr quint16 discoveryPort = 45454;//port
    QUdpSocket sender;
    if (!receiver.bind( QHostAddress::AnyIPv4,discoveryPort, QUdpSocket::ShareAddress |
                QUdpSocket::ReuseAddressHint)) {

        qWarning() << receiver.errorString();
        return 1;
    }

    QObject::connect(&receiver,&QUdpSocket::readyRead,&app,[&receiver](){
        while(receiver.hasPendingDatagrams()){
            QNetworkDatagram packet=receiver.receiveDatagram();
            QByteArray data = packet.data();

            if (data.startsWith("MANKALA_DISCOVERY:")) {
                // 处理玩家信息
                qDebug() << "Received:" << packet.data();
                qDebug()<<"Sender IP:" <<packet.senderAddress().toString();
                qDebug()<<"Sender Port" <<packet.senderPort();

            }else{
                    qDebug() << "please add MANKALA_DISCOVERY:";

            }
        }
    });
    // int _i=0;
    // while(++_i<6){
    //    // _sleep(1000);
    // qint64 n = sender.writeDatagram("Taoyu",QHostAddress::LocalHost,receiver.localPort()
    //     );                          //writeDatagram(消息内容, 目标IP, 目标端口);
    // if (n < 0) {
    //     qWarning() << sender.errorString();
    // } else {
    //     qDebug() << "Sent bytes:" << n;
    // }
    // }

    QTimer sendTimer;
    int count = 0;

    QObject::connect(
        &sendTimer,
        &QTimer::timeout,
        &app,
        [&sender, &receiver, &sendTimer, &count]() {
            count++;
            QByteArray message = "MANKALA_DISCOVERY:Taoyu";
            qint64 n = sender.writeDatagram(
                message,
                QHostAddress::Broadcast,
                discoveryPort
                );

            if (n < 0) {
                qWarning() << sender.errorString();
            } else {
                qDebug() << "Sent:" << message;
            }

            if (count >= 5) {
                sendTimer.stop();
            }
        }
        );

    sendTimer.start(1000);
    return QGuiApplication::exec();
}
