#include "client.h"

Client::Client(const QString& playerName, QHostAddress address, QObject *parent)
    : NetBlock{playerName, address, parent}
{
    m_socket=new QTcpSocket(this);
    connect(m_socket,&QTcpSocket::readyRead,this,&Client::slot_ready_read);
    connect(m_socket,&QTcpSocket::connected,this,[&]{
        send_hello();
    });
    connect(m_socket,&QTcpSocket::disconnected,this, [&]{
        emit sig_disconnected(m_opponentName);
    });
    m_socket->connectToHost(m_address,BIND_PORT);
}

void Client::process_message(QDataStream &datastream, ServiceHeader incHeader)
{
    if(incHeader.stat!=SUCCESS){
        emit sig_error(incHeader.stat);
        return;
    }

    switch (incHeader.type){
    case HELLO:
    {
        datastream >> m_opponentName;
        emit sig_hello(m_opponentName);
        break;
    }
    case CHAT:
    {
        QString message;
        datastream >> message;
        emit sig_chat(m_opponentName, message);
        break;
    }
    default:
        return;
    }
}
