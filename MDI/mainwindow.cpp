#include "mainwindow.h"
#include "Apartment.h"
#include "HotelRoom.h"
#include "ui_apartmentdialog.h"
#include "ui_hotelroomdialog.h"
#include "ui_apartmentlistdialog.h"
#include "ui_hotelroomlistdialog.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QStringList>
#include <cmath>
#include <sstream>

using namespace std;

bool readInt(QLineEdit *field, int &value)
{
    bool ok;
    value = field->text().toInt(&ok);
    return ok;
}

bool readDouble(QLineEdit *field, double &value)
{
    bool ok;
    value = field->text().replace(',', '.').toDouble(&ok);
    return ok && isfinite(value);
}

ApartmentDialog::ApartmentDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui_ApartmentDialog)
{
    ui->setupUi(this);
    connect(ui->pbCreate, &QPushButton::clicked, this, &ApartmentDialog::createApartment);
}

ApartmentDialog::~ApartmentDialog()
{
    delete ui;
}

void ApartmentDialog::createApartment()
{
    int id, number, floor, rooms;
    double area;
    const QString street = ui->leStreet->text().trimmed();

    if (street.isEmpty() || !readInt(ui->leId, id) || !readInt(ui->leNumber, number)
        || !readInt(ui->leFloor, floor) || !readInt(ui->leRooms, rooms)
        || !readDouble(ui->leArea, area))
    {
        QMessageBox::warning(this, "Дані квартири", "Заповніть вулицю та введіть числа в решту полів.");
        return;
    }

    Apartment *apartment = new Apartment(id, number, area, floor, rooms, street.toStdString(),
                                         ui->cbSunnySide->isChecked(), ui->cbCorner->isChecked());
    apartmentCreated(apartment);
    accept();
}

HotelRoomDialog::HotelRoomDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui_HotelRoomDialog)
{
    ui->setupUi(this);
    connect(ui->pbCreate, &QPushButton::clicked, this, &HotelRoomDialog::createHotelRoom);
}

HotelRoomDialog::~HotelRoomDialog()
{
    delete ui;
}

void HotelRoomDialog::createHotelRoom()
{
    int id, number, floor, rooms;
    double price;
    const QString street = ui->leStreet->text().trimmed();

    if (street.isEmpty() || !readInt(ui->leId, id) || !readInt(ui->leNumber, number)
        || !readInt(ui->leFloor, floor) || !readInt(ui->leRooms, rooms)
        || !readDouble(ui->lePricePerDay, price))
    {
        QMessageBox::warning(this, "Дані готельного номера", "Заповніть вулицю та введіть числа в числові поля.");
        return;
    }

    vector<string> services;
    const QStringList lines = ui->pteServices->toPlainText().split('\n');
    for (const QString &line : lines)
    {
        const QString service = line.trimmed();
        if (!service.isEmpty())
            services.push_back(service.toStdString());
    }

    HotelRoom *room = new HotelRoom(id, number, floor, rooms, street.toStdString(), price, services);
    hotelRoomCreated(room);
    accept();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui_MainWindow)
    , apartmentListDialog(new QDialog(this))
    , hotelRoomListDialog(new QDialog(this))
{
    ui->setupUi(this);

    Ui_ApartmentListDialog apartmentListUi;
    apartmentListUi.setupUi(apartmentListDialog);
    apartmentList = apartmentListUi.lwApartments;
    apartmentList->setWordWrap(true);

    Ui_HotelRoomListDialog hotelRoomListUi;
    hotelRoomListUi.setupUi(hotelRoomListDialog);
    hotelRoomList = hotelRoomListUi.lwHotelRooms;
    hotelRoomList->setWordWrap(true);

    connect(ui->pbCreateApartment, &QPushButton::clicked, this, &MainWindow::openApartmentDialog);
    connect(ui->pbCreateHotelRoom, &QPushButton::clicked, this, &MainWindow::openHotelRoomDialog);
    connect(ui->pbToggleApartments, &QPushButton::clicked, this, [this] {
        apartmentListDialog->setVisible(!apartmentListDialog->isVisible());
    });
    connect(ui->pbToggleHotelRooms, &QPushButton::clicked, this, [this] {
        hotelRoomListDialog->setVisible(!hotelRoomListDialog->isVisible());
    });
    connect(ui->pbExit, &QPushButton::clicked, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    for (Apartment *apartment : apartments)
        delete apartment;
    for (HotelRoom *room : hotelRooms)
        delete room;
    delete ui;
}

void MainWindow::openApartmentDialog()
{
    ApartmentDialog dialog(this);
    connect(&dialog, &ApartmentDialog::apartmentCreated, this, &MainWindow::addApartment);
    dialog.exec();
}

void MainWindow::openHotelRoomDialog()
{
    HotelRoomDialog dialog(this);
    connect(&dialog, &HotelRoomDialog::hotelRoomCreated, this, &MainWindow::addHotelRoom);
    dialog.exec();
}

void MainWindow::addApartment(Apartment *apartment)
{
    apartments.push_back(apartment);
    ostringstream text;
    text << *apartment;
    apartmentList->addItem(QString::fromStdString(text.str()).trimmed());
}

void MainWindow::addHotelRoom(HotelRoom *room)
{
    hotelRooms.push_back(room);
    ostringstream text;
    text << *room;
    hotelRoomList->addItem(QString::fromStdString(text.str()).trimmed());
}
