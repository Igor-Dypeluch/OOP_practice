#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDialog>
#include <QMainWindow>
#include <vector>

using namespace std;

class Apartment;
class HotelRoom;
class QListWidget;
class Ui_MainWindow;
class Ui_ApartmentDialog;
class Ui_HotelRoomDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void openApartmentDialog();
    void openHotelRoomDialog();
    void addApartment(Apartment *apartment);
    void addHotelRoom(HotelRoom *room);

private:
    Ui_MainWindow *ui;
    QDialog *apartmentListDialog;
    QDialog *hotelRoomListDialog;
    QListWidget *apartmentList;
    QListWidget *hotelRoomList;
    vector<Apartment *> apartments;
    vector<HotelRoom *> hotelRooms;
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
