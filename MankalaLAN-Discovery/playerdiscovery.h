#ifndef PLAYERDISCOVERY_H
#define PLAYERDISCOVERY_H

#include <QObject>
#include <QTimer>
#include <QString>
#include <QUdpSocket>
#include <QSet>

class PlayerDiscovery : public QObject
{
    Q_OBJECT

public:
    explicit PlayerDiscovery(QObject *parent = nullptr);
    Q_INVOKABLE void startSearch(QString name);
    Q_INVOKABLE void stopSearch();

signals:
    void playerFound(QString name,QString ip,quint16 port,bool replySent);
    void searchFinished();
    void searchError(QString message);

private:
    static constexpr quint16 discoveryPort = 45454;
    QUdpSocket receiver;
    QUdpSocket sender;
    QSet<QString> discoveredPlayers;
    QString myId;
    QString myName;
    QTimer timer;
    int count = 0;
};

#endif
