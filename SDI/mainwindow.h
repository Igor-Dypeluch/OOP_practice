#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Apartment;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void createApartment();
    void showApartment();
    void showApartmentDetails(const QString &title);

    Ui::MainWindow *ui;
    Apartment *apartment = nullptr;
};
#endif // MAINWINDOW_H
