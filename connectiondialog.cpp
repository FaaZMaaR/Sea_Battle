#include "connectiondialog.h"
#include "ui_connectiondialog.h"

ConnectionDialog::ConnectionDialog(QWidget *parent)
    : QDialog(parent), m_re("^[0-9]{1,3}\\.[0-9]{1,3}\\.[0-9]{1,3}\\.[0-9]{1,3}$")
    , ui(new Ui::ConnectionDialog)
{
    ui->setupUi(this);

    setWindowTitle("Connection Settings");

    ui->rb_server->setChecked(true);
    ui->le_ip->setEnabled(false);

    QRegularExpressionValidator* reValidator=new QRegularExpressionValidator(m_re,this);
    ui->le_ip->setValidator(reValidator);

    connect(ui->rb_client,&QRadioButton::clicked,this,[&]{
        ui->le_ip->setEnabled(true);
    });
    connect(ui->rb_server,&QRadioButton::clicked,this,[&]{
        ui->le_ip->setEnabled(false);
    });
    connect(ui->buttonBox,&QDialogButtonBox::accepted,this,[&]{
        if(ui->rb_server->isChecked()){
            emit sig_server(ui->le_name->text());
        }
        else{
            QRegularExpressionMatch match=m_re.match(ui->le_ip->text());
            if(match.hasMatch()){
                emit sig_client(ui->le_name->text(),ui->le_ip->text());
            }
        }
    });
}

ConnectionDialog::~ConnectionDialog()
{
    delete ui;
}
