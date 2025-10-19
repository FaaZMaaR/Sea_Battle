#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>
#include "netblock.h"

class Server : public NetBlock
{
    Q_OBJECT

private:
    QTcpServer* m_tcpServer;

protected:
    void process_message(QDataStream &datastream, ServiceHeader incHeader) override;

public:
    explicit Server(const QString& playerName, QHostAddress address, QObject *parent = nullptr);
};

#endif // SERVER_H
