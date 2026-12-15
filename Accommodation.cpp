#include "Accommodation.h"
#include <iostream>
#include <string>

Accommodation::Accommodation() : id(0), number(0), floor(0), rooms(0), street("") {}

Accommodation::Accommodation(int id, int number, int floor, int rooms, string street)
    : id(id), number(number), floor(floor), rooms(rooms), street(street) {}

Accommodation::Accommodation(const Accommodation& other)
    : id(other.id), number(other.number), floor(other.floor),
      rooms(other.rooms), street(other.street) {}

Accommodation::~Accommodation() {}

int Accommodation::getId() const { return id; }
int Accommodation::getNumber() const { return number; }
int Accommodation::getFloor() const { return floor; }
int Accommodation::getRooms() const { return rooms; }
string Accommodation::getStreet() const { return street; }

void Accommodation::input(istream& in)
{
    cout << "Введіть ID: ";
    in >> id;

    cout << "Введіть номер: ";
    in >> number;

    cout << "Введіть поверх: ";
    in >> floor;

    cout << "Введіть кількість кімнат: ";
    in >> rooms;

    cout << "Введіть вулицю: ";
    getline(in >> ws, street);
}

void Accommodation::output(ostream& out) const
{
    out << "ID: " << id << endl;
    out << "Номер: " << number << endl;
    out << "Поверх: " << floor << endl;
    out << "Кількість кімнат: " << rooms << endl;
    out << "Вулиця: " << street << endl;
}

ostream& operator<<(ostream& out, const Accommodation& obj)
{
    obj.output(out);
    return out;
}

bool Accommodation::operator==(const Accommodation& other) const
{
    return id == other.id &&
           number == other.number &&
           floor == other.floor &&
           rooms == other.rooms &&
           street == other.street;
}
