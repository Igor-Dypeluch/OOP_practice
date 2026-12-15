#include <iostream>
#include <windows.h>
#include <vector>
#include <algorithm>
#include <ctime>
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

    srand(time(0));

    vector<int> odd(10);
    vector<int> even(10);
    vector<int> merged(20);

    for (int i = 0; i < odd.size(); i++)
    {
        odd[i] = i * 10 + rand() % 3 * 2 + 1;
    }

    int k = 0;

    for (auto it = even.begin(); it != even.end(); it++)
    {
        *it = k * 10 + rand() % 3 * 2;
        k++;
    }

    sort(odd.begin(), odd.end());
    sort(even.begin(), even.end());

    merge(odd.begin(), odd.end(),
          even.begin(), even.end(),
          merged.begin());

    cout << "Непарні числа: ";
    for (int i = 0; i < odd.size(); i++)
        cout << odd[i] << " ";

    cout << "\nПарні числа: ";
    for (int i = 0; i < even.size(); i++)
        cout << even[i] << " ";

    cout << "\nОб'єднаний вектор: ";
    for (int i = 0; i < merged.size(); i++)
        cout << merged[i] << " ";

    cout << endl;

    vector<Accommodation*> objects;

    int n;

    cout << "\nВведіть кількість об'єктів: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int choice = menu();

        if (choice == 1)
        {
            Apartment* apartment = new Apartment();

            cin >> *apartment;
            objects.push_back(apartment);
        }
        else if (choice == 2)
        {
            HotelRoom* room = new HotelRoom();

            cin >> *room;
            objects.push_back(room);
        }
    }

    vector<Accommodation*> objects2 = objects;

    for (int i = 0; i < objects.size();)
    {
        if (objects[i]->getType() == "Квартира")
            objects.erase(objects.begin() + i);
        else
            i++;
    }

    for (int i = 0; i < objects2.size();)
    {
        if (objects2[i]->getType() == "Готельний номер")
            objects2.erase(objects2.begin() + i);
        else
            i++;
    }

    cout << "\nПерший вектор:" << endl;

    for (int i = 0; i < objects.size(); i++)
    {
        cout << *objects[i] << endl;
    }

    cout << "\nДругий вектор:" << endl;

    for (int i = 0; i < objects2.size(); i++)
    {
        cout << *objects2[i] << endl;
    }

    for (int i = 0; i < objects.size(); i++)
        delete objects[i];

    for (int i = 0; i < objects2.size(); i++)
        delete objects2[i];

    return 0;
}