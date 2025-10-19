#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Sea Battle");
    ui->pb_chooseShip->setEnabled(false);
    ui->pb_undo->setEnabled(false);
    ui->pb_reset->setEnabled(false);

    m_gameMaster=new GameMaster(this);
    m_field1=new Field(true,m_gameMaster,this);
    m_field2=new Field(false,m_gameMaster,this);
    m_battleshipDialog=new BattleshipDialog(this);
    m_connectionDialog=new ConnectionDialog(this);

    ui->vbox_field1->addWidget(m_field1);
    ui->vbox_field2->addWidget(m_field2);

    connect(m_gameMaster,&GameMaster::sig_log,ui->tb_log,&QTextBrowser::append);
    connect(m_battleshipDialog,&BattleshipDialog::accepted,this,&MainWindow::slot_battleship_dialog_accepted);
    connect(m_gameMaster,&GameMaster::sig_state_changed,this,&MainWindow::slot_game_state_changed);
    connect(m_connectionDialog,&ConnectionDialog::sig_server,this,&MainWindow::slot_setup_server);
    connect(m_connectionDialog,&ConnectionDialog::sig_client,this,&MainWindow::slot_setup_client);

    m_connectionDialog->open();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_chooseShip_clicked()
{
    m_battleshipDialog->fill_ship_count(m_gameMaster->get_first_ship_count());
    m_battleshipDialog->open();
}


void MainWindow::on_pb_advance_clicked()
{
    m_gameMaster->advance();
}

void MainWindow::slot_battleship_dialog_accepted(){
    m_gameMaster->set_current_ship_decks(m_battleshipDialog->get_selected_decks());
}

void MainWindow::slot_game_state_changed(GameState state){
    switch(state){
    case GameState::PLACEMENT:
        ui->pb_chooseShip->setEnabled(true);
        ui->pb_undo->setEnabled(true);
        ui->pb_reset->setEnabled(true);
        break;
    case GameState::WAITING:
        ui->pb_chooseShip->setEnabled(false);
        ui->pb_undo->setEnabled(false);
        ui->pb_reset->setEnabled(false);
        break;
    }
}

void MainWindow::slot_setup_server(QString name){
    ui->lb_name1->setText(name);
    m_netBlock=new Server(name,QHostAddress("127.0.0.1"),this);

    connect(m_netBlock,&NetBlock::sig_disconnected,this,&MainWindow::slot_disconnected);
    connect(m_netBlock,&NetBlock::sig_hello,this,&MainWindow::slot_hello);
    connect(m_netBlock,&NetBlock::sig_chat,this,&MainWindow::slot_chat);
}

void MainWindow::slot_setup_client(QString name, QString address){
    ui->lb_name1->setText(name);
    m_netBlock=new Client(name,QHostAddress(address),this);

    connect(m_netBlock,&NetBlock::sig_disconnected,this,&MainWindow::slot_disconnected);
    connect(m_netBlock,&NetBlock::sig_hello,this,&MainWindow::slot_hello);
    connect(m_netBlock,&NetBlock::sig_chat,this,&MainWindow::slot_chat);
}

void MainWindow::slot_disconnected(QString opponent){
    ui->lb_name2->setText("Null");
    ui->tb_log->append(QString("Net Block: opponent %1 was disconnected").arg(opponent));
}

void MainWindow::slot_hello(QString opponent){
    ui->lb_name2->setText(opponent);
    ui->tb_log->append(QString("Net Block: opponent %1 was connected").arg(opponent));
}

void MainWindow::slot_chat(QString opponent, QString message){
    ui->tb_log->append(QString("%1: %2").arg(opponent).arg(message));
}

void MainWindow::on_pb_undo_clicked()
{
    if(m_gameMaster->get_current_state()==GameState::PLACEMENT){
        m_gameMaster->remove_last_ship();
    }
}


void MainWindow::on_pb_reset_clicked()
{
    if(m_gameMaster->get_current_state()==GameState::PLACEMENT){
        m_gameMaster->clear_navy();
    }
}


void MainWindow::on_pb_send_clicked()
{
    m_netBlock->send_chat(ui->le_chat->text());
    ui->tb_log->append(QString("%1: %2").arg(m_netBlock->get_name()).arg(ui->le_chat->text()));
}

