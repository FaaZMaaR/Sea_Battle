#ifndef PROTOCOL_H
#define PROTOCOL_H

#define ID 0xFFFE

#pragma pack(push, 1)

enum MessageType{
    EMPTY,
    HELLO=100,
    CHAT,
    SHOOT,
    MISSED,
    HIT,
    DESTROYED
};

enum MessageStatus{
    SUCCESS,
    ERROR
};

struct ServiceHeader{
    uint16_t id = ID;
    uint16_t type = 0;
    uint8_t stat = 0;
    uint32_t len = 0;
};

#pragma pack(pop)

#endif // PROTOCOL_H
