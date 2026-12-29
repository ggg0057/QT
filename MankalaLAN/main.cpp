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
#include <QSet>
#include <QUuid>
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
    QSet<QString> discoveredPlayers;
    QString myId = QUuid::createUuid()
                       .toString(QUuid::WithoutBraces);

    qDebug() << "My ID:" << myId;
    if (!receiver.bind( QHostAddress::AnyIPv4,discoveryPort, QUdpSocket::ShareAddress |
                QUdpSocket::ReuseAddressHint)) {

        qWarning() << receiver.errorString();
        return 1;
    }

    QObject::connect(
        &receiver,
        &QUdpSocket::readyRead,
        &app,
        [&receiver, myId, &discoveredPlayers]() {

            while (receiver.hasPendingDatagrams()) {

                QNetworkDatagram packet =
                    receiver.receiveDatagram();

                QByteArray data = packet.data();
                if (!data.startsWith("MANKALA_DISCOVERY:"))
                    continue;
                QList<QByteArray> parts = data.split(':');

                if (parts.size() != 3)
                    continue;

                QString senderId = QString::fromUtf8(parts[1]);
                QString playerName = QString::fromUtf8(parts[2]);
                if (senderId == myId) {
                    qDebug() << "Ignore myself";
                    continue;
                }
                if (discoveredPlayers.contains(senderId))
                    continue;
                discoveredPlayers.insert(senderId);

                qDebug() << "Found player:" << playerName;
                qDebug() << "IP:" << packet.senderAddress().toString();
            }
        }
        );;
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
        [&sender, &sendTimer, &count,myId]() {
            count++;
            QByteArray message =
                "MANKALA_DISCOVERY:" + myId.toUtf8() + ":Taoyu";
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
