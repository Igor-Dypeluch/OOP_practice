#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDialog>
#include <QMainWindow>
#include "sqlitedbmanager.h"

using namespace std;

class Apartment;
class HotelRoom;
class QSqlTableModel;
class Ui_MainWindow;
class Ui_ApartmentDialog;
class Ui_HotelRoomDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void openApartmentDialog();
    void openHotelRoomDialog();
    bool addApartment(Apartment *apartment);
    bool addHotelRoom(HotelRoom *room);

    Ui_MainWindow *ui;
    QDialog *apartmentListDialog;
    QDialog *hotelRoomListDialog;
    SqliteDBManager database;
    QSqlTableModel *apartmentModel = nullptr;
    QSqlTableModel *hotelRoomModel = nullptr;
};

class ApartmentDialog : public QDialog
{
    Q_OBJECT

public:
    ApartmentDialog(QWidget *parent = nullptr);
    ~ApartmentDialog() override;

signals:
    void apartmentCreated(Apartment *apartment);

private:
    void createApartment();
    Ui_ApartmentDialog *ui;
};

class HotelRoomDialog : public QDialog
{
    Q_OBJECT

public:
    HotelRoomDialog(QWidget *parent = nullptr);
    ~HotelRoomDialog() override;

signals:
    void hotelRoomCreated(HotelRoom *room);

private:
    void createHotelRoom();
    Ui_HotelRoomDialog *ui;
};
#endif // MAINWINDOW_H
