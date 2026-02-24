#include "mainwindow.h"
#include "auth.h"
#include <QApplication>


#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    auth login;
    if (login.exec() == QDialog::Accepted) {
    MainWindow w;
    w.show();
    return a.exec();
    }
    return 0;
}
