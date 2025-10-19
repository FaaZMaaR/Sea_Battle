#include "cell.h"

Cell::Cell(int x,int y,int size,QWidget* parent) : QLabel(parent) {
    m_x=x;
    m_y=y;
    setFixedSize(size,size);
    setAlignment(Qt::AlignCenter);
    setStyleSheet("background-color:#aacaff");
}

void Cell::mousePressEvent(QMouseEvent* event){
    emit sig_click(m_x,m_y,event->button());
}

void Cell::mark(CellMark cellMark){
    switch(cellMark){
    case CellMark::EMPTY:
        setStyleSheet("background-color:#aacaff;color:#000000;font-size:20px;font-weight:bold");
        setText("");
        break;
    case CellMark::DECK:
        setStyleSheet("background-color:#000000;color:#000000;font-size:20px;font-weight:bold");
        setText("");
        break;
    case CellMark::ERROR:
        setStyleSheet("background-color:#ff0000;color:#000000;font-size:20px;font-weight:bold");
        setText("");
        break;
    case CellMark::MISS:
        setStyleSheet("background-color:#aacaff;color:#000000;font-size:20px;font-weight:bold");
        setText("*");
        break;
    case CellMark::HIT:
        setStyleSheet("background-color:#000000;color:#ff0000;font-size:20px;font-weight:bold");
        setText("X");
        break;
    case CellMark::SELECTION:
        setStyleSheet("background-color:#ffff00;color:#000000;font-size:20px;font-weight:bold");
        setText("");
        break;
    }
}
