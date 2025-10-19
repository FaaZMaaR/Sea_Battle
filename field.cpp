#include "field.h"

Field::Field(bool firstField,GameMaster* gameMaster,QWidget* parent) : QWidget(parent) {
    m_firstField=firstField;
    m_gameMaster=gameMaster;
    m_grid=new QGridLayout(this);
    m_grid->setSpacing(2);
    for(int i=0; i<m_gameMaster->get_field_size(); ++i){
        m_cells.push_back(QVector<Cell*>(m_gameMaster->get_field_size()));
        for(int j=0; j<m_gameMaster->get_field_size(); ++j){
            Cell* cell=new Cell(j,i,m_cellSize,this);
            connect(cell,&Cell::sig_click,this,&Field::slot_cell_clicked);
            m_grid->addWidget(cell,i,j);
            m_cells[i][j]=cell;
        }
    }
    if(m_firstField){
        connect(m_gameMaster,&GameMaster::sig_send_map_1,this,&Field::slot_update_field);
        connect(m_gameMaster,&GameMaster::sig_send_current_ship,this,&Field::slot_draw_current_ship);
    }
    else{
        connect(m_gameMaster,&GameMaster::sig_send_map_2,this,&Field::slot_update_field);
    }
}

void Field::slot_cell_clicked(int x,int y,Qt::MouseButton mouseButton){
    if(m_gameMaster->get_current_state()==GameState::PLACEMENT && m_firstField){
        switch(mouseButton){
        case Qt::LeftButton:
            m_gameMaster->set_current_ship_position(x,y);
            break;
        case Qt::RightButton:
            m_gameMaster->change_current_ship_orientation();
            break;
        }
    }
}

void Field::slot_update_field(const QVector<QVector<CellMark>>& cellMap){
    for(int i=0; i<m_gameMaster->get_field_size(); ++i){
        for(int j=0; j<m_gameMaster->get_field_size(); ++j){
            m_cells[i][j]->mark(cellMap[i][j]);
        }
    }
}

void Field::slot_draw_current_ship(const Battleship& ship,bool isCorrect){
    CellMark mark;
    if(isCorrect){
        mark=CellMark::DECK;
    }
    else{
        mark=CellMark::ERROR;
    }
    for(int i=0;i<ship.m_decks;++i){
        if(ship.m_horizontal){
            if(ship.m_x+i>=m_gameMaster->get_field_size()){
                break;
            }
            m_cells[ship.m_y][ship.m_x+i]->mark(mark);
        }
        else{
            if(ship.m_y+i>=m_gameMaster->get_field_size()){
                break;
            }
            m_cells[ship.m_y+i][ship.m_x]->mark(mark);
        }
    }
}
