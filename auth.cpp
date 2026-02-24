#include "auth.h"
#include "ui_auth.h"
#include <QMessageBox>

// Change the : QWidget(parent) to : QDialog(parent)
auth::auth(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::auth)
{
    ui->setupUi(this);
}

auth::~auth()
{
    delete ui;
}

void auth::on_loginBtn_clicked() {
    QString username = ui->userEdit->text();
    QString password = ui->passEdit->text();

    if (username == "admin" && password == "admin123") {
        accept(); // This will now work!
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid Username or Password");
    }
}
