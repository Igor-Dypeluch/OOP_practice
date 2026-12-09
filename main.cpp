#include <iostream>
#include <windows.h>
#include "Apartment.h"
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    Apartment apartment1, apartment2, apartment3;

    cin >> apartment1 >> apartment2 >> apartment3;
    cout << apartment1 << endl;
    cout << apartment2 << endl;
    cout << apartment3 << endl;

    if (apartment1 == apartment2)
        cout << "Квартири однакові" << endl;
    else
        cout << "Квартири різні" << endl;
}
