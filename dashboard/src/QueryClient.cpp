#include "QueryClient.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

namespace monitor {

QueryClient::QueryClient(const QString& host, quint16 port, QObject* parent)
			: QObject(parent), socket_(new QTcpSocket(this))
{
    // 1. Connecting socket signals to our slots
    connect(socket_, &QTcpSocket::connected, this, &QueryClient::onConnected);
    connect(socket_, &QTcpSocket::readyRead, this, &QueryClient::onReadyRead);
    connect(socket_, &QTcpSocket::errorOccurred, this, &QueryClient::onErrorOccurred);

    // 2. Initiating connection (non-blocking)
    qDebug() << "[QueryClient] Connecting to" << host << ":" << port;
    socket_->connectToHost(host, port);
}

void QueryClient::queryLast(const QString& hostId, int limit)
{
    if (socket_->state() != QAbstractSocket::ConnectedState) {
       emit errorOccurred("Not connected to server.");
       return;
    }

    // making JSON
    QJsonObject req;
    req["type"] = "query";
    req["v"] = 1;
    req["host_id"] = hostId;
    req["limit"] = limit;

    // Convert to bytes and add \n
    QJsonDocument doc(req);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";

    // sending
    socket_->write(data);
}

void QueryClient::onConnected() {
    qDebug() << "[QueryClient] connected successfully!";
    emit connected();
}
void QueryClient::onReadyRead() {
    // Reading new data
    buffer_.append(socket_->readAll());

    int pos;
    while ((pos = buffer_.indexOf('\n')) != -1) {
        QByteArray line = buffer_.left(pos);
        buffer_.remove(0, pos + 1);

        if (line.isEmpty()) continue;

        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(line, &parseError);

        if (parseError.error != QJsonParseError::NoError){
        qWarning() << "[QueryClient] JSON parse error:" << parseError.errorString();
        continue;
        }

        QJsonObject obj = doc.object();
        if (obj["type"].toString() == "result") {
        QJsonArray samples = obj["samples"].toArray();
        emit samplesReceived(samples);
        }
    }
}

void QueryClient::onErrorOccurred(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    emit errorOccurred(socket_->errorString());
}
}//namespace monitor
