#include "auth.h"
#include "ui_auth.h"

auth::auth(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::auth)
{
    ui->setupUi(this);
}

auth::~auth()
{
    delete ui;
}

void auth::on_loginBtn_clicked()
{
#include "logindialog.h"
#include "ui_logindialog.h"
#include <QMessageBox>

    void LoginDialog::on_loginBtn_clicked() {
        QString username = ui->userEdit->text();
        QString password = ui->passEdit->text();

        if (username == "admin" && password == "admin123") {
            accept();
        } else {
            QMessageBox::warning(this, "Login Failed", "Invalid Username or Password");
            ui->passEdit->clear();
        }
    }
}

