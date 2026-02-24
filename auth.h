#ifndef AUTH_H
#define AUTH_H

#include <QWidget>

namespace Ui {
class auth;
}

class auth : public QWidget
{
    Q_OBJECT

public:
    explicit auth(QWidget *parent = nullptr);
    ~auth();

private slots:
    void on_loginBtn_clicked();

private:
    Ui::auth *ui;
};

#endif // AUTH_H
