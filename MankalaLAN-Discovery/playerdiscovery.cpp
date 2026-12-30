    #include "playerdiscovery.h"
#include <QUuid>
#include <QNetworkDatagram>
#include <QHostAddress>
#include <QDebug>
PlayerDiscovery::PlayerDiscovery(QObject *parent):QObject{parent}
{
    myId = QUuid::createUuid().toString(QUuid::WithoutBraces);


    connect(&receiver, &QUdpSocket::readyRead, this, [this]() {

                while (receiver.hasPendingDatagrams()) {
                    auto packet = receiver.receiveDatagram();
                    QByteArray data = packet.data();
                    if (!timer.isActive())
                        continue;
                    if (!data.startsWith("MANKALA_DISCOVERY:"))
                        continue;
                    auto parts=data.split(':');
                    if (parts.size() != 3 || data.size() > 256 || discoveredPlayers.size() >= 128)
                        continue;
                    QString senderId = QString::fromUtf8(parts[1]);
                    QString playerName = QString::fromUtf8(parts[2]);
                    if (senderId.isEmpty() || playerName.trimmed().isEmpty() || senderId == myId)
                        continue;
                    if (discoveredPlayers.contains(senderId))
                        continue;
                    discoveredPlayers.insert(senderId);
                    // Reply once per peer, even if its Wi-Fi filters incoming broadcasts.
                    const auto address = packet.senderAddress();
                    const QByteArray reply = "MANKALA_DISCOVERY:" + myId.toUtf8() + ":" + myName.toUtf8();
                    const bool sent = sender.writeDatagram(reply, address, discoveryPort) == reply.size();
                    emit playerFound(playerName,packet.senderAddress().toString(),packet.senderPort(), sent);
                }
            });
    connect(&timer, &QTimer::timeout,this, [this]() {
                QByteArray message ="MANKALA_DISCOVERY:"+myId.toUtf8()+":"+myName.toUtf8();
                if (sender.writeDatagram(
                        message,
                        QHostAddress::Broadcast,
                        discoveryPort)<0) {
                    emit searchError(sender.errorString());
                    stopSearch();
                    return;
                }
                count++;
                if (count >= 10) {
                    stopSearch();
                }
            });
}
void PlayerDiscovery::startSearch(QString name){

    discoveredPlayers.clear();
    myName = name.trimmed();
    count=0;
    if (myName.isEmpty() || myName.contains(':') ){
        qWarning()<<"Invalid player name";
        emit searchFinished();
        return;
    }
    if(!receiver.bind(QHostAddress::AnyIPv4, discoveryPort,QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)){
        emit searchError(receiver.errorString());
        emit searchFinished();
        return;
    }

    timer.start(1000);
}

void PlayerDiscovery::stopSearch()
{
    if (!timer.isActive())
        return;
    timer.stop();
    receiver.close();
    emit searchFinished();
}
