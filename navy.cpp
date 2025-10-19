#include "navy.h"

Navy::Navy() {}

void Navy::add_ship(const Battleship& ship){
    m_ships.push_back(ship);
}

Battleship Navy::remove_ship(){
    Battleship lastShip=m_ships.back();
    m_ships.pop_back();
    return lastShip;
}

QVector<int> Navy::get_ships_count(){
    QVector<int> count(4,0);
    for(auto& ship : m_ships){
        if(ship.m_decks==1){
            ++count[0];
        }
        else if(ship.m_decks==2){
            ++count[1];
        }
        else if(ship.m_decks==3){
            ++count[2];
        }
        else{
            ++count[3];
        }
    }
    return count;
}

int Navy::get_total_count(){
    return m_ships.size();
}

void Navy::clear(){
    m_ships.clear();
}

QVector<Battleship>& Navy::get_ships(){
    return m_ships;
}
