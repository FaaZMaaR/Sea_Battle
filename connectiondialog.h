#ifndef CONNECTIONDIALOG_H
#define CONNECTIONDIALOG_H

#include <QDialog>
#include <QRegularExpressionValidator>

namespace Ui {
class ConnectionDialog;
}

class ConnectionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConnectionDialog(QWidget *parent = nullptr);
    ~ConnectionDialog();

private:
    Ui::ConnectionDialog *ui;
    QRegularExpression m_re;

signals:
    void sig_server(QString);
    void sig_client(QString,QString);
};

#endif // CONNECTIONDIALOG_H
