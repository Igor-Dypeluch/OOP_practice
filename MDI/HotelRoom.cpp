#include "HotelRoom.h"

HotelRoom::HotelRoom() : Accommodation(), pricePerDay(0), services() {}

HotelRoom::HotelRoom(int id, int number, int floor, int rooms, string street,
                     double pricePerDay, vector<string> services)
    : Accommodation(id, number, floor, rooms, street), pricePerDay(pricePerDay), services(services) {}

HotelRoom::HotelRoom(const HotelRoom& other)
    : Accommodation(other), pricePerDay(other.pricePerDay), services(other.services) {}

HotelRoom::~HotelRoom() {}

string HotelRoom::getType() const { return "Готельний номер"; }
double HotelRoom::getPricePerDay() const { return pricePerDay; }
vector<string> HotelRoom::getServices() const { return services; }

istream& operator>>(istream& in, HotelRoom& room)
{
    room.input(in);

    cout << "Введіть вартість проживання за день: ";
    in >> room.pricePerDay;

    int count = 0;

    cout << "Введіть кількість додаткових послуг: ";
    in >> count;

    room.services.clear();

    for (int i = 0; i < count; i++)
    {
        string service;

        cout << "Введіть послугу " << i + 1 << ": ";
        getline(in >> ws, service);

        room.services.push_back(service);
    }

    return in;
}

ostream& operator<<(ostream& out, const HotelRoom& room)
{
    room.output(out);

    out << "Вартість за день: " << room.pricePerDay << endl;
    out << "Додаткові послуги: " << endl;

    for (const string& service : room.services)
    {
        out << service << endl;
    }

    return out;
}

bool HotelRoom::operator==(const HotelRoom& other) const
{
    return Accommodation::operator==(other) &&
           pricePerDay == other.pricePerDay &&
           services == other.services;
}