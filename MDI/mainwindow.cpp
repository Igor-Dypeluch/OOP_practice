#include "mainwindow.h"
#include "Apartment.h"
#include "HotelRoom.h"
#include "ui_apartmentdialog.h"
#include "ui_hotelroomdialog.h"
#include "ui_apartmentlistdialog.h"
#include "ui_hotelroomlistdialog.h"
#include "ui_mainwindow.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlTableModel>
#include <QStringList>
#include <cmath>

using namespace std;

QSqlTableModel *setupTable(QTableView *view, QSqlDatabase db, const QString &table,
                          const QStringList &headers)
{
    QSqlTableModel *model = new QSqlTableModel(view, db);
    model->setTable(table);
    model->setSort(0, Qt::AscendingOrder);
    model->select();
    for (int i = 0; i < headers.size(); i++)
        model->setHeaderData(i, Qt::Horizontal, headers[i]);

    view->setModel(model);
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    view->horizontalHeader()->setStretchLastSection(true);
    view->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    return model;
}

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

    Ui_HotelRoomListDialog hotelRoomListUi;
    hotelRoomListUi.setupUi(hotelRoomListDialog);

    connect(ui->pbCreateApartment, &QPushButton::clicked, this, &MainWindow::openApartmentDialog);
    connect(ui->pbCreateHotelRoom, &QPushButton::clicked, this, &MainWindow::openHotelRoomDialog);
    connect(ui->pbToggleApartments, &QPushButton::clicked, this, [this] {
        apartmentListDialog->setVisible(!apartmentListDialog->isVisible());
    });
    connect(ui->pbToggleHotelRooms, &QPushButton::clicked, this, [this] {
        hotelRoomListDialog->setVisible(!hotelRoomListDialog->isVisible());
    });
    connect(ui->pbExit, &QPushButton::clicked, this, &MainWindow::close);

    database.connectToDataBase();
    if (!database.getDB().isOpen() || !database.createTables())
    {
        ui->pbCreateApartment->setEnabled(false);
        ui->pbCreateHotelRoom->setEnabled(false);
        QMessageBox::warning(this, "SQLite", "Не вдалося відкрити базу даних або створити таблиці.");
        return;
    }

    apartmentModel = setupTable(apartmentListUi.tvApartments, database.getDB(), "apartments",
                                {"ID", "Номер", "Поверх", "Кімнати", "Вулиця", "Площа, м²",
                                 "Сонячна сторона (0/1)", "Кутова (0/1)"});
    hotelRoomModel = setupTable(hotelRoomListUi.tvHotelRooms, database.getDB(), "hotel_rooms",
                                {"ID", "Номер", "Поверх", "Кімнати", "Вулиця", "Ціна за добу", "Послуги"});
}

MainWindow::~MainWindow()
{
    delete apartmentModel;
    delete hotelRoomModel;
    database.closeDataBase();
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
    const bool saved = database.inserIntoTable(*apartment);
    delete apartment;
    if (saved)
        apartmentModel->select();
    else
        QMessageBox::warning(this, "SQLite", "Не вдалося зберегти квартиру. Перевірте, чи її ID унікальний.");
}

void MainWindow::addHotelRoom(HotelRoom *room)
{
    const bool saved = database.inserIntoTable(*room);
    delete room;
    if (saved)
        hotelRoomModel->select();
    else
        QMessageBox::warning(this, "SQLite", "Не вдалося зберегти номер. Перевірте, чи його ID унікальний.");
}
