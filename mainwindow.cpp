#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 4; j++) {
            seats[i][j] = 0;


            int buttonIndex = (i * 4) + j + 1;
            QString btnName = (buttonIndex == 1) ? "pushButton" : QString("pushButton_%1").arg(buttonIndex);

            seatButtons[i][j] = findChild<QPushButton*>(btnName);

            if(seatButtons[i][j]) {
                connect(seatButtons[i][j], &QPushButton::clicked, this, &MainWindow::handleSeatClick);
            }
        }
    }

    loadData();
    updateUI();
}

MainWindow::~MainWindow() {
    saveData();
    Passenger* current = head;
    while (current != nullptr) {
        Passenger* next = current->next;
        delete current;
        current = next;
    }
    delete ui;
}
void MainWindow::on_cancelButton_clicked() {
    bool ok;
    int id = QInputDialog::getInt(this, "Cancel Ticket", "Enter Ticket ID:", 0, 1000, 9999, 1, &ok);

    if (!ok) return;

    Passenger *temp = head;
    Passenger *prev = nullptr;

    // 1. Linear Search through Linked List
    while (temp != nullptr && temp->ticketID != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        QMessageBox::warning(this, "Error", "Ticket ID not found!");
        return;
    }

    int seatIndex = temp->seatNo - 1;
    int r = seatIndex / 4;
    int c = seatIndex % 4;
    int vacatedSeat = temp->seatNo;
    seats[r][c] = 0;

    // 3. Delete node from Linked List
    if (prev == nullptr) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    QString cancelledName = temp->name;
    delete temp;

    QMessageBox::information(this, "Cancelled", "Ticket for " + cancelledName + " cancelled.");


    if (!waitingList.isEmpty()) {
        QString nextPerson = waitingList.dequeue(); // FIFO: Get the first person who was waiting


        seats[r][c] = 1;
        Passenger* newP = new Passenger{ticketCounter++, nextPerson, vacatedSeat, head};
        head = newP;

        QMessageBox::information(this, "Seat Reassigned",
                                 QString("%1 was moved from the waiting list to vacated Seat %2.")
                                     .arg(nextPerson).arg(vacatedSeat));
    }


    selectedSeatNumber = -1; // Deselect any active seat highlight
    updateUI();
    saveData();
}
void MainWindow::handleSeatClick() {
    QPushButton* clickedButton = qobject_cast<QPushButton*>(sender());
    if (!clickedButton) return;

    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 4; j++) {
            if(seatButtons[i][j] == clickedButton)
            {

                selectedSeatNumber = (i * 4) + j + 1;
                ui->nameInput->setPlaceholderText("Target Seat: " + QString::number(selectedSeatNumber));

                updateUI();
                clickedButton->setStyleSheet("background-color: #f1c40f; color: black; border: 2px solid white;");
                return;
            }
        }
    }
}

void MainWindow::on_bookButton_clicked() {
    QString name = ui->nameInput->text();

    if(name.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter a passenger name!");
        return;
    }

    if(selectedSeatNumber == -1) {
        QMessageBox::warning(this, "Error", "Please select a seat on the bus first!");
        return;
    }

    int seatIdx = selectedSeatNumber - 1;
    int r = seatIdx / 4;
    int c = seatIdx % 4;

    if(seats[r][c] == 0) {
        seats[r][c] = 1;
        Passenger* newP = new Passenger{ticketCounter++, name, selectedSeatNumber, head};
        head = newP;
        QMessageBox::information(this, "Success", name + " booked Seat " + QString::number(selectedSeatNumber));
        ui->nameInput->clear();
        selectedSeatNumber = -1;
    }
    else {
        waitingList.enqueue(name); // Add to the back of the line
        QMessageBox::information(this, "Waitlist", "Seat " + QString::number(selectedSeatNumber) +
                                                       " is occupied. " + name + " added to Waiting List.");
        ui->nameInput->clear();
    }

    updateUI();
    saveData();
}

void MainWindow::on_searchButton_clicked() {
    QString searchName = QInputDialog::getText(this, "Search", "Enter Passenger Name:");
    if (searchName.isEmpty()) return;

    Passenger* temp = head;
    bool found = false;
    while (temp != nullptr) {
        if (temp->name.contains(searchName, Qt::CaseInsensitive)) {
            QMessageBox::information(this, "Found",
                                     QString("Passenger: %1\nTicket ID: %2\nSeat: %3")
                                         .arg(temp->name).arg(temp->ticketID).arg(temp->seatNo));
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) QMessageBox::warning(this, "Not Found", "Passenger not in manifest.");
}
void MainWindow::updateUI() {
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 4; j++) {
            if(seatButtons[i][j]) {
                if(seats[i][j] == 1) {

                    seatButtons[i][j]->setStyleSheet("background-color: #e74c3c; color: white; border-radius: 5px; font-weight: bold;");
                } else {

                    seatButtons[i][j]->setStyleSheet("background-color: #2ecc71; color: white; border-radius: 5px;");
                }
            }
        }
    }
    ui->passengerList->clear();
    Passenger* temp = head;
    while(temp != nullptr) {
        ui->passengerList->addItem(QString("ID: %1 | Name: %2 | Seat: %3")
                                       .arg(temp->ticketID)
                                       .arg(temp->name)
                                       .arg(temp->seatNo));
        temp = temp->next;
    }




    if(ui->waitingListDisplay) {
        ui->waitingListDisplay->clear();


        QQueue<QString> tempQueue = waitingList;
        int position = 1;
        while(!tempQueue.isEmpty()) {
            ui->waitingListDisplay->addItem(QString("%1. %2")
                                                .arg(position++)
                                                .arg(tempQueue.dequeue()));
        }
    }

    if(ui->waitingListLabel) {
        ui->waitingListLabel->setText("Waiting List: " + QString::number(waitingList.size()));

        if(waitingList.size() > 0) {
            ui->waitingListLabel->setStyleSheet("color: #e67e22; font-weight: bold;");
        } else {
            ui->waitingListLabel->setStyleSheet("color: #7f8c8d;");
        }
    }
}
// File Storage
void MainWindow::saveData() {
    QFile file("busdata.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ticketCounter << "\n";
        Passenger* temp = head;
        while(temp) {
            out << "P|" << temp->ticketID << "|" << temp->name << "|" << temp->seatNo << "\n";
            temp = temp->next;
        }

        QQueue<QString> tempQueue = waitingList;
        while(!tempQueue.isEmpty()){
            out << "W|" << tempQueue.dequeue() << "\n";
        }
        file.close();
    }
}

void MainWindow::loadData() {
    QFile file("busdata.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    if (!in.atEnd()) ticketCounter = in.readLine().toInt();

    waitingList.clear(); // Clear existing queue before loading

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList data = line.split("|");

        if(data.isEmpty()) continue;


        if(data[0] == "P" && data.size() >= 4) {
            Passenger* n = new Passenger{data[1].toInt(), data[2], data[3].toInt(), head};
            head = n;
            int s = data[3].toInt() - 1;
            seats[s/4][s%4] = 1;
        }

        else if(data[0] == "W" && data.size() >= 2) {
            waitingList.enqueue(data[1]);
        }
    }
    file.close();
}

void MainWindow::on_searchwait_clicked()
{
        QString searchName = QInputDialog::getText(this, "Search Queue", "Enter Passenger Name:");
        if (searchName.isEmpty()) return;

        // Use a temporary copy of the Queue
        QQueue<QString> tempQueue = waitingList;
        bool found = false;
        int position = 1;

        while (!tempQueue.isEmpty()) {
            QString entry = tempQueue.dequeue();

            // Check if the search term exists in this entry
            if (entry.contains(searchName, Qt::CaseInsensitive)) {
                QMessageBox::information(this, "Found in Queue",
                                         QString("Passenger: %1\nQueue Position: %2").arg(entry).arg(position));
                found = true;
                break;
            }
            position++;
        }

        if (!found) {
            QMessageBox::warning(this, "Not Found", "Passenger is not in the waiting list.");
        }
    }


