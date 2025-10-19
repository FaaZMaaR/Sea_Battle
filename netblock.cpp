#include "netblock.h"

NetBlock::NetBlock(const QString& playerName, QHostAddress address, QObject *parent)
    : QObject{parent}, m_playerName{playerName}, m_opponentName{"Null"}, m_address{address}
{}

QDataStream &operator >>(QDataStream &out, ServiceHeader &data){

    out >> data.id;
    out >> data.type;
    out >> data.stat;
    out >> data.len;

    return out;
}

QDataStream &operator <<(QDataStream &in, ServiceHeader &data){

    in << data.id;
    in << data.type;
    in << data.stat;
    in << data.len;

    return in;
}

void NetBlock::slot_ready_read()
{
    QDataStream incStream(m_socket);

    if(incStream.status() != QDataStream::Ok){
        QMessageBox msg;
        msg.setIcon(QMessageBox::Warning);
        msg.setText("Ошибка открытия входящего потока для чтения данных!");
        msg.exec();
    }

    ServiceHeader servHeader;

    while(incStream.atEnd() == false){
        if(servHeader.type == 0){
            if(m_socket->bytesAvailable() < sizeof(ServiceHeader)){
                return;
            }
            incStream >> servHeader;
            if(servHeader.id != ID){
                uint16_t hdr = 0;
                while(incStream.atEnd()){
                    incStream >> hdr;
                    if(hdr == ID){
                        incStream >> servHeader.type;
                        incStream >> servHeader.stat;
                        incStream >> servHeader.len;
                        break;
                    }
                }
            }
        }
        if(m_socket->bytesAvailable() < servHeader.len){
            return;
        }
        else{
            process_message(incStream, servHeader);
            servHeader.type = 0;
            servHeader.stat = 0;
            servHeader.len = 0;
        }
    }
}

void NetBlock::send_hello(){
    ServiceHeader header;
    header.type=HELLO;
    header.stat=SUCCESS;
    header.len=m_playerName.size();
    QByteArray sendData;
    QDataStream outStream(&sendData,QIODevice::WriteOnly);
    outStream << header << m_playerName;
    m_socket->write(sendData);
}

void NetBlock::send_chat(const QString& message){
    ServiceHeader header;
    header.type=CHAT;
    header.stat=SUCCESS;
    header.len=message.size();
    QByteArray sendData;
    QDataStream outStream(&sendData,QIODevice::WriteOnly);
    outStream << header << message;
    m_socket->write(sendData);
}

QString NetBlock::get_name(){
    return m_playerName;
}
