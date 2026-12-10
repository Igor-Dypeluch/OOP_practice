#include <iostream>
#include <windows.h>
#include "Apartment.h"
#include "HotelRoom.h"

using namespace std;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Apartment apartment1, apartment2;
    HotelRoom room1, room2;

    cout << "Введення першої квартири:" << endl;
    cin >> apartment1;

    cout << "\nВведення другої квартири:" << endl;
    cin >> apartment2;

    cout << "\nВведення першого готельного номера:" << endl;
    cin >> room1;

    cout << "\nВведення другого готельного номера:" << endl;
    cin >> room2;

    cout << "\nПерша квартира:" << endl;
    cout << apartment1;

    cout << "\nДруга квартира:" << endl;
    cout << apartment2;

    cout << "\nПерший готельний номер:" << endl;
    cout << room1;

    cout << "\nДругий готельний номер:" << endl;
    cout << room2;

    cout << "\nПорівняння квартир:" << endl;

    if (apartment1 == apartment2)
        cout << "Квартири однакові" << endl;
    else
        cout << "Квартири різні" << endl;

    cout << "\nПорівняння готельних номерів:" << endl;

    if (room1 == room2)
        cout << "Готельні номери однакові" << endl;
    else
        cout << "Готельні номери різні" << endl;

    return 0;
}