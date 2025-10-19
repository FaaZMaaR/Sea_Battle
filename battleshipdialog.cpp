#include "battleshipdialog.h"
#include "ui_battleshipdialog.h"

BattleshipDialog::BattleshipDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::BattleshipDialog)
{
    ui->setupUi(this);

    setWindowTitle("Choose Battleship Type");
    ui->rb_oneDeck->setChecked(true);
}

BattleshipDialog::~BattleshipDialog()
{
    delete ui;
}

void BattleshipDialog::fill_ship_count(QVector<int> shipCount){
    ui->lb_oneDeck->setText(QString("%1/4").arg(shipCount[0]));
    ui->lb_twoDeck->setText(QString("%1/3").arg(shipCount[1]));
    ui->lb_threeDeck->setText(QString("%1/2").arg(shipCount[2]));
    ui->lb_fourDeck->setText(QString("%1/1").arg(shipCount[3]));
}

int BattleshipDialog::get_selected_decks(){
    if(ui->rb_oneDeck->isChecked()){
        return 1;
    }
    else if(ui->rb_twoDeck->isChecked()){
        return 2;
    }
    else if(ui->rb_threeDeck->isChecked()){
        return 3;
    }
    else{
        return 4;
    }
}
