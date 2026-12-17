#include "mainwindow.h"
#include "Apartment.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <cmath>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->pbCreateObject, &QPushButton::clicked, this, &MainWindow::createApartment);
    connect(ui->actCreateObject, &QAction::triggered, this, &MainWindow::createApartment);
    connect(ui->actShowObject, &QAction::triggered, this, &MainWindow::showApartment);
    connect(ui->actExit, &QAction::triggered, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    delete apartment;
    delete ui;
}

void MainWindow::createApartment()
{
    const QString idText = ui->leId->text().trimmed();
    const QString numberText = ui->leNumber->text().trimmed();
    const QString areaText = ui->leArea->text().trimmed();
    const QString floorText = ui->leFloor->text().trimmed();
    const QString roomsText = ui->leRooms->text().trimmed();
    const QString street = ui->leStreet->text().trimmed();

    if (idText.isEmpty() || numberText.isEmpty() || areaText.isEmpty()
        || floorText.isEmpty() || roomsText.isEmpty() || street.isEmpty())
    {
        QMessageBox::warning(this, "Дані квартири", "Заповніть усі обов’язкові поля.");
        return;
    }

    bool idOk, numberOk, areaOk, floorOk, roomsOk;
    const int id = idText.toInt(&idOk);
    const int number = numberText.toInt(&numberOk);
    const double area = QString(areaText).replace(',', '.').toDouble(&areaOk);
    const int floor = floorText.toInt(&floorOk);
    const int rooms = roomsText.toInt(&roomsOk);

    if (!idOk || !numberOk || !areaOk || !isfinite(area) || !floorOk || !roomsOk)
    {
        QMessageBox::warning(this, "Дані квартири",
                             "Введіть числа в поля ID, номера, площі, поверху й кількості кімнат.");
        return;
    }

    Apartment *newApartment = new Apartment(id, number, area, floor, rooms,
                                            street.toStdString(),
                                            ui->cbSunnySide->isChecked(),
                                            ui->cbCorner->isChecked());
    delete apartment;
    apartment = newApartment;
    showApartmentDetails("Об’єкт створено");
}

void MainWindow::showApartment()
{
    if (!apartment)
    {
        QMessageBox::information(this, "Дані квартири", "Спочатку створіть об’єкт.");
        return;
    }

    showApartmentDetails("Створений об’єкт");
}

void MainWindow::showApartmentDetails(const QString &title)
{
    QMessageBox message(this);
    message.setIcon(QMessageBox::Information);
    message.setWindowTitle(title);
    message.setTextFormat(Qt::PlainText);
    message.setText(QString::fromStdString(apartment->toString()));
    message.setStandardButtons(QMessageBox::Ok);
    message.exec();
}
