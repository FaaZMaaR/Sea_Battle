#ifndef STRUCTS_H
#define STRUCTS_H

enum class GameState{
    START,
    WAITING,
    PLACEMENT,
    SHOOTING,
    TAKING_SHOT
};

enum class CellMark{
    EMPTY,
    DECK,
    ERROR,
    MISS,
    HIT,
    SELECTION
};

#endif // STRUCTS_H
