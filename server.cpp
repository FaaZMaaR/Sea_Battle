#include "server.h"

Server::Server(const QString& playerName, QHostAddress address, QObject *parent)
    : NetBlock{playerName, address, parent}
{
    m_tcpServer = new QTcpServer(this);
    if(m_tcpServer->listen(QHostAddress::Any, BIND_PORT)){
        qDebug() << "Server started on port: " << BIND_PORT;
    }
    else{
        qDebug() << "Error start server!";
    }

    connect(m_tcpServer, &QTcpServer::newConnection, this, [&]{

        m_socket = m_tcpServer->nextPendingConnection();

        connect(m_socket, &QTcpSocket::readyRead, this, &Server::slot_ready_read);

        connect(m_socket, &QTcpSocket::disconnected, this, [&]{
            m_socket->deleteLater();
            emit sig_disconnected(m_opponentName);
        });
    });
}

void Server::process_message(QDataStream &datastream, ServiceHeader incHeader)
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
        send_hello();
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
