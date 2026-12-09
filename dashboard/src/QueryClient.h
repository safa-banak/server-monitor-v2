#pragma once

#include <QObject>
#include <QTcpSocket>
#include <QJsonArray>
#include <QString>

namespace monitor {


class QueryClient : public QObject {
    Q_OBJECT

public:
    explicit QueryClient(const QString& host, quint16 port,
				 QObject* parent = nullptr);
    void queryLast(const QString& hostId, int limit);

signals:
    void samplesReceived(const QJsonArray& samples);
    void errorOccurred(const QString& message);
    void connected();
private slots:
    void onConnected();
    void onReadyRead();
    void onErrorOccurred(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket* socket_;
    QByteArray buffer_;
};

}  // namespace monitor
