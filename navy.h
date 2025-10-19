#ifndef NAVY_H
#define NAVY_H

#include <QVector>
#include "battleship.h"

class Navy
{
private:
    QVector<Battleship> m_ships;

public:
    Navy();

    void add_ship(const Battleship& ship);
    Battleship remove_ship();
    QVector<int> get_ships_count();
    int get_total_count();
    void clear();
    QVector<Battleship>& get_ships();
};

#endif // NAVY_H
