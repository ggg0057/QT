#ifndef PLAYERDISCOVERY_H
#define PLAYERDISCOVERY_H

#include <QObject>
#include <QTimer>
#include <QString>

class PlayerDiscovery : public QObject
{
    Q_OBJECT

public:
    explicit PlayerDiscovery(QObject *parent = nullptr);
    Q_INVOKABLE void startSearch();
    Q_INVOKABLE void stopSearch();

signals:
    void playerFound(QString name);
    void searchFinished();

private:
    QTimer timer;
    int count = 0;
};

#endif