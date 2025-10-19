#ifndef BATTLESHIPDIALOG_H
#define BATTLESHIPDIALOG_H

#include <QDialog>

namespace Ui {
class BattleshipDialog;
}

class BattleshipDialog : public QDialog
{
    Q_OBJECT

public:
    explicit BattleshipDialog(QWidget *parent = nullptr);
    ~BattleshipDialog();

    void fill_ship_count(QVector<int> shipCount);
    int get_selected_decks();

private:
    Ui::BattleshipDialog *ui;
};

#endif // BATTLESHIPDIALOG_H
