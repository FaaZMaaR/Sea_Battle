#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "field.h"
#include "battleshipdialog.h"
#include "connectiondialog.h"
#include "gamemaster.h"
#include "server.h"
#include "client.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pb_chooseShip_clicked();    
    void on_pb_advance_clicked();

    void on_pb_undo_clicked();

    void on_pb_reset_clicked();

    void on_pb_send_clicked();

public slots:
    void slot_battleship_dialog_accepted();
    void slot_game_state_changed(GameState);
    void slot_setup_server(QString);
    void slot_setup_client(QString,QString);
    void slot_disconnected(QString);
    void slot_hello(QString);
    void slot_chat(QString,QString);

private:
    Ui::MainWindow *ui;
    Field* m_field1;
    Field* m_field2;
    BattleshipDialog* m_battleshipDialog;
    ConnectionDialog* m_connectionDialog;
    GameMaster* m_gameMaster;
    NetBlock* m_netBlock;
};
#endif // MAINWINDOW_H
