#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QDebug>
#include <QTimer>
#include <memory>

namespace {
constexpr int timeoutMs = 2000;
constexpr auto local = QHostAddress::LocalHost;
const auto message = QByteArrayLiteral("qt-network-check");

bool checkUdp()
{
    QUdpSocket receiver, sender;
    if (!receiver.bind(QHostAddress(local), 0))
        return false;
    if (sender.writeDatagram(message, local, receiver.localPort()) != message.size())
        return false;
    if (!receiver.hasPendingDatagrams() && !receiver.waitForReadyRead(timeoutMs))
        return false;

    QByteArray data(receiver.pendingDatagramSize(), Qt::Uninitialized);
    return receiver.readDatagram(data.data(), data.size()) == message.size() && data == message;
}

bool transfer(QTcpSocket &from, QTcpSocket &to)
{
    if (from.write(message) != message.size())
        return false;
    while (from.bytesToWrite() > 0) {
        if (!from.waitForBytesWritten(timeoutMs))
            return false;
    }
    QByteArray data;
    while (data.size() < message.size()) {
        if (!to.bytesAvailable() && !to.waitForReadyRead(timeoutMs))
            return false;
        data += to.readAll();
    }
    return data == message;
}

bool checkTcp()
{
    QTcpServer server;
    QTcpSocket client;
    if (!server.listen(local, 0))
        return false;
    client.connectToHost(local, server.serverPort());
    if (!client.waitForConnected(timeoutMs))
        return false;
    if (!server.hasPendingConnections() && !server.waitForNewConnection(timeoutMs))
        return false;
    std::unique_ptr<QTcpSocket> peer(server.nextPendingConnection());
    return peer && transfer(client, *peer) && transfer(*peer, client);
}
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    const bool testing = app.arguments().contains("--check");
    const bool udpOk = checkUdp();
    const bool tcpOk = checkTcp();
    qInfo() << "Qt" << qVersion() << "UDP loopback:" << udpOk << "TCP echo:" << tcpOk;

    QQmlApplicationEngine engine;
    engine.setInitialProperties({{"udpOk", udpOk}, {"tcpOk", tcpOk},
                                 {"qtVersion", QString::fromLatin1(qVersion())},
                                 {"visible", !testing}});
    engine.load(QUrl("qrc:/src/Main.qml"));
    if (engine.rootObjects().isEmpty())
        return 2;
    if (testing)
        QTimer::singleShot(0, &app, &QCoreApplication::quit);
    const int status = app.exec();
    return testing && !(udpOk && tcpOk) ? 1 : status;
}
