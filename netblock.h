#ifndef NETBLOCK_H
#define NETBLOCK_H

#include <QObject>
#include <QTcpSocket>
#include <QMessageBox>
#include "protocol.h"
#include "battleship.h"

const uint16_t BIND_PORT=5775;

class NetBlock : public QObject
{
    Q_OBJECT

protected:
    QString m_playerName;
    QString m_opponentName;
    QHostAddress m_address;
    QTcpSocket* m_socket;
    virtual void process_message(QDataStream &datastream, ServiceHeader incHeader)=0;

public:
    explicit NetBlock(const QString& playerName, QHostAddress address, QObject *parent = nullptr);
    void send_hello();
    void send_chat(const QString& message);
    void send_coords(int x, int y, MessageType type);
    void send_ship(const Battleship& ship);
    QString get_name();

protected slots:
    void slot_ready_read();

signals:
    void sig_connected(QString);
    void sig_disconnected(QString);
    void sig_error(uint8_t);
    void sig_hello(QString);
    void sig_chat(QString,QString);
};

QDataStream &operator >>(QDataStream &out, ServiceHeader &data);

QDataStream &operator <<(QDataStream &in, ServiceHeader &data);

#endif // NETBLOCK_H
