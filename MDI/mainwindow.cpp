#include "mainwindow.h"
#include "Apartment.h"
#include "HotelRoom.h"
#include "ui_apartmentdialog.h"
#include "ui_hotelroomdialog.h"
#include "ui_apartmentlistdialog.h"
#include "ui_hotelroomlistdialog.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlTableModel>
#include <QStringList>
#include <QTextStream>
#include <QtLogging>
#include <cmath>
#include <stdexcept>

using namespace std;

static void writeLog(QtMsgType type, const QMessageLogContext &context, const QString &message)
{
    QFile file("logfile.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
    {
        QTextStream stream(&file);
        stream << qFormatLogMessage(type, context, message) << '\n';
    }
}

QSqlTableModel *setupTable(QTableView *view, QSqlDatabase db, const QString &table,
                          const QStringList &headers)
{
    QSqlTableModel *model = new QSqlTableModel(view, db);
    model->setTable(table);
    model->setSort(0, Qt::AscendingOrder);
    if (!model->select())
    {
        const QString error = model->lastError().text();
        delete model;
        throw runtime_error(error.toStdString());
    }
    for (int i = 0; i < headers.size(); i++)
        model->setHeaderData(i, Qt::Horizontal, headers[i]);

    view->setModel(model);
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    view->horizontalHeader()->setStretchLastSection(true);
    view->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    return model;
}

int readInt(QLineEdit *field, const char *error)
{
    bool ok;
    const int value = field->text().toInt(&ok);
    if (!ok)
        throw invalid_argument(error);
    return value;
}

double readDouble(QLineEdit *field, const char *error)
{
    bool ok;
    const double value = field->text().replace(',', '.').toDouble(&ok);
    if (!ok || !isfinite(value))
        throw invalid_argument(error);
    return value;
}

static void refreshTable(QSqlTableModel *model, QWidget *parent)
{
    if (!model->select())
    {
        const QString error = model->lastError().text();
        qCritical("Оновлення таблиці %s: %s", qUtf8Printable(model->tableName()), qUtf8Printable(error));
        QMessageBox::warning(parent, "SQLite", "Запис збережено, але таблицю не вдалося оновити.");
    }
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
    try
    {
        const QString street = ui->leStreet->text().trimmed();
        if (street.isEmpty())
            throw invalid_argument("Введіть назву вулиці.");

        const int id = readInt(ui->leId, "Введіть ціле число в поле ID.");
        const int number = readInt(ui->leNumber, "Введіть ціле число в поле номера.");
        const int floor = readInt(ui->leFloor, "Введіть ціле число в поле поверху.");
        const int rooms = readInt(ui->leRooms, "Введіть цілу кількість кімнат.");
        const double area = readDouble(ui->leArea, "Введіть число в поле площі.");
        Apartment *apartment = new Apartment(id, number, area, floor, rooms, street.toStdString(),
                                             ui->cbSunnySide->isChecked(), ui->cbCorner->isChecked());
        apartmentCreated(apartment);
    }
    catch (const invalid_argument &error)
    {
        qWarning("Введення даних квартири: %s", error.what());
        QMessageBox::warning(this, "Дані квартири", QString::fromUtf8(error.what()));
    }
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
    try
    {
        const QString street = ui->leStreet->text().trimmed();
        if (street.isEmpty())
            throw invalid_argument("Введіть назву вулиці.");

        const int id = readInt(ui->leId, "Введіть ціле число в поле ID.");
        const int number = readInt(ui->leNumber, "Введіть ціле число в поле номера.");
        const int floor = readInt(ui->leFloor, "Введіть ціле число в поле поверху.");
        const int rooms = readInt(ui->leRooms, "Введіть цілу кількість кімнат.");
        const double price = readDouble(ui->lePricePerDay, "Введіть число в поле ціни.");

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
    }
    catch (const invalid_argument &error)
    {
        qWarning("Введення даних готельного номера: %s", error.what());
        QMessageBox::warning(this, "Дані готельного номера", QString::fromUtf8(error.what()));
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui_MainWindow)
    , apartmentListDialog(new QDialog(this))
    , hotelRoomListDialog(new QDialog(this))
{
    qSetMessagePattern("%{time yyyy-MM-dd hh:mm:ss} [%{type}] %{message}");
    qInstallMessageHandler(writeLog);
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

    try
    {
        database.connectToDataBase();
        database.createTables();
        apartmentModel = setupTable(apartmentListUi.tvApartments, database.getDB(), "apartments",
                                    {"ID", "Номер", "Поверх", "Кімнати", "Вулиця", "Площа, м²",
                                     "Сонячна сторона (0/1)", "Кутова (0/1)"});
        hotelRoomModel = setupTable(hotelRoomListUi.tvHotelRooms, database.getDB(), "hotel_rooms",
                                    {"ID", "Номер", "Поверх", "Кімнати", "Вулиця", "Ціна за добу", "Послуги"});
    }
    catch (const runtime_error &error)
    {
        qCritical("Підготовка бази даних SQLite: %s", error.what());
        ui->pbCreateApartment->setEnabled(false);
        ui->pbCreateHotelRoom->setEnabled(false);
        QMessageBox::warning(this, "SQLite", "Не вдалося відкрити базу даних або підготувати таблиці. "
                                            "Подробиці записано в logfile.txt.");
    }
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
    connect(&dialog, &ApartmentDialog::apartmentCreated, this, [this, &dialog](Apartment *apartment) {
        if (addApartment(apartment))
            dialog.accept();
    });
    dialog.exec();
}

void MainWindow::openHotelRoomDialog()
{
    HotelRoomDialog dialog(this);
    connect(&dialog, &HotelRoomDialog::hotelRoomCreated, this, [this, &dialog](HotelRoom *room) {
        if (addHotelRoom(room))
            dialog.accept();
    });
    dialog.exec();
}

bool MainWindow::addApartment(Apartment *apartment)
{
    bool saved = false;
    try
    {
        saved = database.inserIntoTable(*apartment);
    }
    catch (const runtime_error &error)
    {
        qWarning("Збереження квартири (ID %d): %s", apartment->getId(), error.what());
        QMessageBox::warning(this, "SQLite", QString::fromUtf8(error.what()));
    }
    delete apartment;
    if (saved)
        refreshTable(apartmentModel, this);
    return saved;
}

bool MainWindow::addHotelRoom(HotelRoom *room)
{
    bool saved = false;
    try
    {
        saved = database.inserIntoTable(*room);
    }
    catch (const runtime_error &error)
    {
        qWarning("Збереження готельного номера (ID %d): %s", room->getId(), error.what());
        QMessageBox::warning(this, "SQLite", QString::fromUtf8(error.what()));
    }
    delete room;
    if (saved)
        refreshTable(hotelRoomModel, this);
    return saved;
}
