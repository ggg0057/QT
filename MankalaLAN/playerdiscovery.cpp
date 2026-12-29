#include "playerdiscovery.h"

PlayerDiscovery::PlayerDiscovery(QObject *parent)
    : QObject{parent}
{
    connect(&timer, &QTimer::timeout, this, [this]() {
        count++;
        QString name = QString("Player%1").arg(count);
        emit playerFound(name);
        if (count >= 5) {
            stopSearch();
        }
    });
}

void PlayerDiscovery::startSearch()
{
    count = 0;
    timer.start(1000);
}

void PlayerDiscovery::stopSearch()
{
    timer.stop();
    emit searchFinished();
}