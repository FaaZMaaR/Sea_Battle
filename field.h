#ifndef FIELD_H
#define FIELD_H

#include <QWidget>
#include <QGridLayout>
#include "cell.h"
#include "gamemaster.h"

class Field : public QWidget
{
    Q_OBJECT

private:
    bool m_firstField;
    int m_cellSize=40;
    QGridLayout* m_grid;
    QVector<QVector<Cell*>> m_cells;
    GameMaster* m_gameMaster;

public:
    Field(bool firstMap,GameMaster* gameMaster,QWidget* parent=nullptr);

public slots:
    void slot_cell_clicked(int x,int y,Qt::MouseButton mouseButton);
    void slot_update_field(const QVector<QVector<CellMark>>& cellMap);
    void slot_draw_current_ship(const Battleship& ship,bool isCorrect);
};

#endif // FIELD_H
