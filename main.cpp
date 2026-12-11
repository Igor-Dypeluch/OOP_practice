#include <iostream>
#include <windows.h>
#include "Apartment.h"
#include "HotelRoom.h"

using namespace std;

int menu()
{
    int choice;

    do
    {
        cout << "\n1. Квартира"<< endl;
        cout << "2. Готельний номер"<< endl;
        cout << "Виберіть тип об'єкта: "<< endl;
        cin >> choice;
    } while (choice != 1 && choice != 2);

    return choice;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Accommodation* objects[5] = {};

    for (int i = 0; i < 5; i++)
    {
        cout << "Створення об'єкта "<< i + 1<< endl;

        int choice = menu();

        if (choice == 1)
        {
            Apartment* apartment = new Apartment();
            objects[i] = apartment;
            cin >> *apartment;
        }
        else if (choice == 2)
        {
            HotelRoom* room = new HotelRoom();
            objects[i] = room;
            cin >> *room;
        }
    }

    cout << "\nДані всіх об'єктів:" << endl;

    for (int i = 0; i < 5; i++)
    {
        cout << "\nОб'єкт " << i + 1 << endl;
        cout << "Тип об'єкта: " << objects[i]->getType() << endl;

        if (objects[i]->getType() == "Квартира")
            cout << *(Apartment*)objects[i];
        else if (objects[i]->getType() == "Готельний номер")
            cout << *(HotelRoom*)objects[i];
    }

    for (int i = 0; i < 5; i++)
    {
        delete objects[i];
    }

    return 0;
}