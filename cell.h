#ifndef CELL_H
#define CELL_H

#include <QLabel>
#include <QMouseEvent>
#include "structs.h"

class Cell : public QLabel
{
    Q_OBJECT

private:
    int m_x;
    int m_y;

protected:
    virtual void mousePressEvent(QMouseEvent* event);

public:
    Cell(int x,int y,int size,QWidget* parent=nullptr);
    void mark(CellMark cellMark);

signals:
    void sig_click(int,int,Qt::MouseButton);
};

#endif // CELL_H
