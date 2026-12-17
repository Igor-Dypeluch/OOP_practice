#include <iostream>
#include <windows.h>
#include <list>
#include <map>
#include <vector>
#include <algorithm>
#include <ctime>
#include "Apartment.h"
#include "HotelRoom.h"

using namespace std;

void printList(const list<int>& numbers)
{
    for (auto it = numbers.begin(); it != numbers.end(); ++it)
    {
        cout << *it << " ";
    }
    cout << endl;
}

void sortList(list<int>& numbers)
{
    vector<int> temp(numbers.begin(), numbers.end());

    sort(temp.begin(), temp.end());

    copy(temp.begin(), temp.end(), numbers.begin());
}

int menu()
{
    int choice = 0;

    cout << "\n1. Додати об'єкти в map" << endl;
    cout << "2. Знайти об'єкт за ID" << endl;
    cout << "3. Вивести всі об'єкти" << endl;
    cout << "0. Вихід" << endl;
    cout << "Ваш вибір: ";
    cin >> choice;

    return choice;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    srand(time(0));

    list<int> odd;
    list<int> even(10);
    list<int> merged;

    for (int i = 0; i < 10; i++)
    {
        odd.push_back(i * 10 + rand() % 3 * 2 + 1);
    }

    int k = 0;

    for (auto it = even.begin(); it != even.end(); it++)
    {
        *it = k * 10 + rand() % 3 * 2;
        k++;
    }

    sortList(odd);
    sortList(even);

    merge(odd.begin(), odd.end(),
          even.begin(), even.end(),
          back_inserter(merged));

    cout << "Непарні числа: ";
    printList(odd);

    cout << "Парні числа: ";
    printList(even);

    cout << "Об'єднаний список: ";
    printList(merged);

    cout << endl;

    map<int, Accommodation*> objects;

    while (true)
    {
        int choice = menu();

        if (choice == 0)
            break;

        if (choice == 1)
        {
            int n = 0;

            cout << "\nВведіть кількість об'єктів: ";
            cin >> n;

            for (int i = 0; i < n; i++)
            {
                int type = 0;

                cout << "\n1. Квартира" << endl;
                cout << "2. Готельний номер" << endl;
                cout << "Оберіть тип об'єкта: ";
                cin >> type;

                Accommodation* object;

                if (type == 1)
                {
                    Apartment* apartment = new Apartment();

                    cin >> *apartment;
                    object = apartment;
                }
                else if (type == 2)
                {
                    HotelRoom* room = new HotelRoom();

                    cin >> *room;
                    object = room;
                }
                else
                {
                    cout << "Невідомий тип об'єкта." << endl;
                    continue;
                }

                int id = object->getId();
                if (!objects.emplace(id, object).second)
                {
                    cout << "Об'єкт з ID " << id << " вже існує." << endl;
                    delete object;
                }
            }
        }
        else if (choice == 2)
        {
            int id = 0;
            cout << "Введіть ID: ";
            cin >> id;

            auto it = objects.find(id);
            if (it != objects.end())
                cout << *it->second << endl;
            else
                cout << "Об'єкт з ID " << id << " не знайдено." << endl;
        }
        else if (choice == 3)
        {
            for (const auto& [id, object] : objects)
                cout << *object << endl;
        }
    }

    for (const auto& [id, object] : objects)
        delete object;

    return 0;
}