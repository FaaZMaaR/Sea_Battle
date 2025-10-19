#ifndef GAMEMASTER_H
#define GAMEMASTER_H

#include <QObject>
#include "structs.h"
#include "navy.h"

class GameMaster : public QObject
{
    Q_OBJECT

private:
    GameState m_state;
    int m_fieldSize=10;
    QVector<int> m_maxCount;
    QVector<QVector<CellMark>> m_cellMap1;
    QVector<QVector<CellMark>> m_cellMap2;
    Navy m_navy1;
    Navy m_navy2;
    Battleship m_currentShip;
    bool m_shipCorrect=true;

public:
    explicit GameMaster(QObject *parent = nullptr);

    void advance();
    GameState get_current_state();
    int get_field_size();
    QVector<int> get_first_ship_count();
    QVector<int> get_second_ship_count();
    void set_current_ship_position(int x,int y);
    void change_current_ship_orientation();
    void set_current_ship_decks(int decks);
    bool is_ship_interfere();
    void check_ship();
    void add_ship_to_map(const Battleship& ship);
    void remove_last_ship();
    void clear_navy();
    void clear_map_1();
    void clear_map_2();
    void add_navy_to_map();

signals:
    void sig_log(QString);
    void sig_state_changed(GameState);
    void sig_send_map_1(const QVector<QVector<CellMark>>&);
    void sig_send_map_2(const QVector<QVector<CellMark>>&);
    void sig_send_current_ship(const Battleship&,bool);
};

#endif // GAMEMASTER_H
