#include "HotelRoom.h"

HotelRoom::HotelRoom()
    : id(0), number(0), floor(0), rooms(0),
      street(""), pricePerDay(0), services() {}

HotelRoom::HotelRoom(int id, int number, int floor,
                     int rooms, string street,
                     double pricePerDay, vector<string> services)
    : id(id), number(number), floor(floor), rooms(rooms),
      street(street), pricePerDay(pricePerDay), services(services) {}

HotelRoom::HotelRoom(const HotelRoom& other)
    : id(other.id), number(other.number),
      floor(other.floor), rooms(other.rooms),
      street(other.street), pricePerDay(other.pricePerDay),
      services(other.services) {}

HotelRoom::~HotelRoom() {}

int HotelRoom::getId() const { return id; }
int HotelRoom::getNumber() const { return number; }
int HotelRoom::getFloor() const { return floor; }
int HotelRoom::getRooms() const { return rooms; }
string HotelRoom::getStreet() const { return street; }
double HotelRoom::getPricePerDay() const { return pricePerDay; }
vector<string> HotelRoom::getServices() const { return services; }

istream& operator>>(istream& in, HotelRoom& room)
{
    cout << "Введіть ID: ";
    in >> room.id;

    cout << "Введіть номер кімнати: ";
    in >> room.number;

    cout << "Введіть поверх: ";
    in >> room.floor;

    cout << "Введіть кількість кімнат: ";
    in >> room.rooms;

    cout << "Введіть вулицю: ";
    getline(in >> ws, room.street);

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
    out << "ID: " << room.id << endl;
    out << "Номер кімнати: " << room.number << endl;
    out << "Поверх: " << room.floor << endl;
    out << "Кількість кімнат: " << room.rooms << endl;
    out << "Вулиця: " << room.street << endl;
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
    return id == other.id &&
           number == other.number &&
           floor == other.floor &&
           rooms == other.rooms &&
           street == other.street &&
           pricePerDay == other.pricePerDay &&
           services == other.services;
}