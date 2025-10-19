#ifndef CLIENT_H
#define CLIENT_H

#include "netblock.h"

class Client : public NetBlock
{
    Q_OBJECT

protected:
    void process_message(QDataStream &datastream, ServiceHeader incHeader) override;

public:
    explicit Client(const QString& playerName, QHostAddress address, QObject *parent = nullptr);
};

#endif // CLIENT_H
