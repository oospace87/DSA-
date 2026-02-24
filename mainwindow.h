#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QQueue>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// DSA Structure: Passenger Node
struct Passenger {
    int ticketID;
    QString name;
    int seatNo;
    Passenger* next;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow(); // Destructor to clean memory

private slots:
    void on_bookButton_clicked();   // Logic for the Book button
    void handleSeatClick();         // Logic for the 20 push buttons
    void on_cancelButton_clicked();
    void on_searchButton_clicked();
    void on_searchwait_clicked();
private:
    Ui::MainWindow *ui;
    int selectedSeatNumber = -1;

    // DSA Members
    Passenger* head = nullptr;      // Linked List head
    QQueue<QString> waitingList;    // Queue for waiting passengers
    int seats[5][4];                // Matrix for seat status (0=empty, 1=booked)
    QPushButton* seatButtons[5][4]; // Array to manage UI buttons
    int ticketCounter = 1000;       // Global Ticket ID counter

    void updateUI();                // Refreshes colors and the List Widget
    void saveData();                // Writes to .txt
    void loadData();                // Reads from .txt
};

#endif // MAINWINDOW_H
