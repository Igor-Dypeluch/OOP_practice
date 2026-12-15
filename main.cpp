#include <iostream>
#include <windows.h>
#include "Vector.h"
#include "Apartment.h"
#include "HotelRoom.h"

using namespace std;

int menu()
{
    int choice;

    do
    {
        cout << "\n1. Квартира" << endl;
        cout << "2. Готельний номер" << endl;
        cout << "Оберіть тип об'єкта: ";
        cin >> choice;

    } while (cin && choice != 1 && choice != 2);

    return choice;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);


    Vector<int> integers;
    Vector<long> longs;
    Vector<float> floats;
    Vector<double> doubles;

    integers.push_back(10);
    integers.push_back(20);

    longs.push_back(100000L);
    longs.push_back(200000L);

    floats.push_back(2.5f);
    floats.push_back(4.5f);

    doubles.push_back(3.14159);
    doubles.push_back(6.28318);

    cout << "int: ";
    for (int i = 0; i < integers.getSize(); i++)
        cout << integers[i] << " ";

    cout << "\nlong: ";
    for (int i = 0; i < longs.getSize(); i++)
        cout << longs[i] << " ";

    cout << "\nfloat: ";
    for (int i = 0; i < floats.getSize(); i++)
        cout << floats[i] << " ";

    cout << "\ndouble: ";
    for (int i = 0; i < doubles.getSize(); i++)
        cout << doubles[i] << " ";

    cout << "\n\nКількість елементів: "
         << integers.getSize() << endl;

    cout << "Місткість: "
         << integers.getCapasity() << endl;

    cout << "Перший елемент: "
         << integers.at(0) << endl;

    integers.pop_back();

    cout << "Розмір після pop_back: "
         << integers.getSize() << endl;

    Vector<Accommodation*> objects;

    Apartment* apartment1 = new Apartment(
        1, 25, 65.5, 3, 2, "Шевченка", true, false);

    Apartment* apartment2 = new Apartment(
        2, 30, 80.5, 4, 3, "Франка", false, true);

    HotelRoom* room1 = new HotelRoom(
        3, 101, 1, 2, "Грушевського",
        1500, {"Міні-бар", "Сніданок"});

    HotelRoom* room2 = new HotelRoom(
        4, 205, 2, 3, "Шевченка",
        2000, {"Прибирання", "Wi-Fi"});

    objects.push_back(apartment1);
    objects.push_back(apartment2);
    objects.push_back(room1);
    objects.push_back(room2);

    cout << "\nТипи об'єктів:" << endl;

    for (int i = 0; i < objects.getSize(); i++)
    {
        cout << "Об'єкт " << i + 1 << ": "
             << objects[i]->getType() << endl;
    }

    for (int i = 0; i < objects.getSize(); i++)
    {
        delete objects[i];
    }

    return 0;
}