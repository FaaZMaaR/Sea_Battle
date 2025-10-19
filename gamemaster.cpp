#include "gamemaster.h"

GameMaster::GameMaster(QObject *parent)
    : QObject{parent}
{
    m_state=GameState::START;

    m_maxCount.push_back(4);
    m_maxCount.push_back(3);
    m_maxCount.push_back(2);
    m_maxCount.push_back(1);

    for(int i=0; i<m_fieldSize; ++i){
        m_cellMap1.push_back(QVector<CellMark>(m_fieldSize));
        m_cellMap2.push_back(QVector<CellMark>(m_fieldSize));
        for(int j=0; j<m_fieldSize; ++j){
            m_cellMap1[i][j]=CellMark::EMPTY;
            m_cellMap2[i][j]=CellMark::EMPTY;
        }
    }
}

void GameMaster::advance(){
    switch(m_state){
    case GameState::START:
        m_state=GameState::PLACEMENT;
        emit sig_send_map_1(m_cellMap1);
        emit sig_send_map_2(m_cellMap2);
        emit sig_send_current_ship(m_currentShip,m_shipCorrect);
        emit sig_log("Game Master: Battleship placement state");
        emit sig_state_changed(m_state);
        break;
    case GameState::PLACEMENT:
        if(m_shipCorrect){
            m_navy1.add_ship(m_currentShip);
            add_ship_to_map(m_currentShip);
            if(m_navy1.get_total_count()==10){
                m_state=GameState::WAITING;
                emit sig_log("Game Master: Battleships placed, please wait...");
                emit sig_state_changed(m_state);
            }
        }
        else{
            emit sig_log("Game Master: Cannot place ship");
        }
        break;
    }
}

GameState GameMaster::get_current_state(){
    return m_state;
}

int GameMaster::get_field_size(){
    return m_fieldSize;
}

QVector<int> GameMaster::get_first_ship_count(){
    return m_navy1.get_ships_count();
}

QVector<int> GameMaster::get_second_ship_count(){
    return m_navy2.get_ships_count();
}

void GameMaster::set_current_ship_position(int x,int y){
    m_currentShip.m_x=x;
    m_currentShip.m_y=y;
    check_ship();
    emit sig_send_map_1(m_cellMap1);
    emit sig_send_current_ship(m_currentShip,m_shipCorrect);
}

void GameMaster::change_current_ship_orientation(){
    m_currentShip.m_horizontal=!m_currentShip.m_horizontal;
    check_ship();
    emit sig_send_map_1(m_cellMap1);
    emit sig_send_current_ship(m_currentShip,m_shipCorrect);
}

void GameMaster::set_current_ship_decks(int decks){
    m_currentShip.m_decks=decks;
    check_ship();
    emit sig_send_map_1(m_cellMap1);
    emit sig_send_current_ship(m_currentShip,m_shipCorrect);
}

bool GameMaster::is_ship_interfere(){
    for(int k=0; k<m_currentShip.m_decks; ++k){
        int x=m_currentShip.m_x;
        int y=m_currentShip.m_y;
        if(m_currentShip.m_horizontal){
            x+=k;
        }
        else{
            y+=k;
        }
        for(int i=-1; i<2; ++i){
            for(int j=-1; j<2; ++j){
                if(x+j<0 || x+j>=m_fieldSize || y+i<0 || y+i>=m_fieldSize){
                    continue;
                }
                if(m_cellMap1[y+i][x+j]!=CellMark::EMPTY){
                    return true;
                }
            }
        }
    }
    return false;
}

void GameMaster::check_ship(){
    m_shipCorrect=true;
    QVector<int> shipsCount=m_navy1.get_ships_count();
    if(shipsCount[0]>=4 && m_currentShip.m_decks==1){
        m_shipCorrect=false;
        return;
    }
    if(shipsCount[1]>=3 && m_currentShip.m_decks==2){
        m_shipCorrect=false;
        return;
    }
    if(shipsCount[2]>=2 && m_currentShip.m_decks==3){
        m_shipCorrect=false;
        return;
    }
    if(shipsCount[3]>=1 && m_currentShip.m_decks==4){
        m_shipCorrect=false;
        return;
    }
    if(m_currentShip.m_x+m_currentShip.m_decks>10 && m_currentShip.m_horizontal){
        m_shipCorrect=false;
        return;
    }
    if(m_currentShip.m_y+m_currentShip.m_decks>10 && !m_currentShip.m_horizontal){
        m_shipCorrect=false;
        return;
    }
    if(is_ship_interfere()){
        m_shipCorrect=false;
        return;
    }
}

void GameMaster::add_ship_to_map(const Battleship& ship){
    for(int i=0; i<ship.m_decks; ++i){
        if(ship.m_horizontal){
            m_cellMap1[ship.m_y][ship.m_x+i]=CellMark::DECK;
        }
        else{
            m_cellMap1[ship.m_y+i][ship.m_x]=CellMark::DECK;
        }
    }
}

void GameMaster::remove_last_ship(){
    m_currentShip=m_navy1.remove_ship();
    check_ship();
    clear_map_1();
    add_navy_to_map();
    emit sig_send_map_1(m_cellMap1);
    emit sig_send_current_ship(m_currentShip,m_shipCorrect);
}

void GameMaster::clear_navy(){
    m_navy1.clear();
    check_ship();
    clear_map_1();
    emit sig_send_map_1(m_cellMap1);
    emit sig_send_current_ship(m_currentShip,m_shipCorrect);
}

void GameMaster::clear_map_1(){
    for(int i=0; i<m_fieldSize; ++i){
        for(int j=0; j<m_fieldSize; ++j){
            m_cellMap1[i][j]=CellMark::EMPTY;
        }
    }
}

void GameMaster::clear_map_2(){
    for(int i=0; i<m_fieldSize; ++i){
        for(int j=0; j<m_fieldSize; ++j){
            m_cellMap2[i][j]=CellMark::EMPTY;
        }
    }
}

void GameMaster::add_navy_to_map(){
    for(auto& ship : m_navy1.get_ships()){
        add_ship_to_map(ship);
    }
}
