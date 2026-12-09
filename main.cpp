#include <iostream>
#include <windows.h>
#include "Apartment.h"
#include "HotelRoom.h"
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    HotelRoom room;

    cin >> room;

    cout << endl << room;

    return 0;
}
