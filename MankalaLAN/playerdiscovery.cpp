#include "playerdiscovery.h"
#include "playerdiscovery.h"
#include <QNetworkDatagram>
#include <QHostAddress>
#include <QDebug>
PlayerDiscovery::PlayerDiscovery(QObject *parent):QObject{parent}
{
    myId = QUuid::createUuid()
    .toString(QUuid::WithoutBraces);

    // 接收广播
    connect(&receiver, &QUdpSocket::readyRead, this, [this]() {

                while (receiver.hasPendingDatagrams()) {
                    auto packet = receiver.receiveDatagram();
                    QByteArray data = packet.data();
                    if (!timer.isActive())
                        continue;
                    if (!data.startsWith("MANKALA_DISCOVERY:"))
                        continue;
                    auto parts = data.split(':');
                    if (parts.size() != 3)
                        continue;
                    QString senderId = QString::fromUtf8(parts[1]);
                    QString playerName = QString::fromUtf8(parts[2]);
                    if (senderId == myId)
                        continue;
                    if (discoveredPlayers.contains(senderId))
                        continue;
                    discoveredPlayers.insert(senderId);
                    qDebug()<<"Found player:"<<playerName;
                    emit playerFound(playerName);
                }
            });
    connect(&timer, &QTimer::timeout,this, [this]() {
                QByteArray message ="MANKALA_DISCOVERY:" +myId.toUtf8() + ":" +                    myName.toUtf8();
                if (sender.writeDatagram(
                        message,
                        QHostAddress::Broadcast,
                        discoveryPort)<0) {
                    qWarning()<<sender.errorString();
                }
                count++;
                if (count >= 10) {
                    stopSearch();
                }
            });
}
void PlayerDiscovery::startSearch(QString name){

    discoveredPlayers.clear();
    myName=name;
    count=0;
    if (myName.isEmpty()){
        qWarning()<<"Invalid player name";
        emit searchFinished();
        return;
    }
    if(!receiver.bind(QHostAddress::AnyIPv4, discoveryPort,QUdpSocket::ShareAddress)){
        qWarning()<<receiver.errorString();
        emit searchFinished();
        return;
    }

    timer.start(1000);
}







