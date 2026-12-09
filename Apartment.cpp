#include "Apartment.h"
#include "iostream"

Apartment::Apartment()
    : id(0), number(0), area(0), floor(0), rooms(0), street(""), sunnySide(false), corner(false) {}

Apartment::Apartment(int id, int number, double area, int floor, int rooms, string street, bool sunnySide, bool corner)
    : id(id), number(number), area(area), floor(floor),
      rooms(rooms), street(street),
      sunnySide(sunnySide), corner(corner) {}

Apartment::Apartment(const Apartment &other)
    : id(other.id), number(other.number),
      area(other.area), floor(other.floor),
      rooms(other.rooms), street(other.street),
      sunnySide(other.sunnySide), corner(other.corner) {}

Apartment::~Apartment() {}

int Apartment::getId() const { return id; }
int Apartment::getNumber() const { return number; }
double Apartment::getArea() const { return area; }
int Apartment::getFloor() const { return floor; }
int Apartment::getRooms() const { return rooms; }
string Apartment::getStreet() const { return street; }
bool Apartment::isSunnySide() const { return sunnySide; }
bool Apartment::isCorner() const { return corner; }
istream& operator>>(istream& in, Apartment& apartment) {
    cout <<"Введіть ID: ";
    in >> apartment.id;

    cout <<"Введіть номер квартири: ";
    in >> apartment.number;

    cout <<"Введіть площу квартири: ";
    in >> apartment.area;

    cout <<"Введіть поверх: ";
    in >> apartment.floor;

    cout << "Введіть кількість кімнат: ";
    in >> apartment.rooms;

    cout << "Введіть назву вулиці: ";
    getline(in >> ws, apartment.street);

    cout << "Сонячна сторона (1 - так, 0 - ні): ";
    in >> apartment.sunnySide;

    cout << "Кутова квартира (1 - так, 0 - ні): ";
    in >> apartment.corner;

    return in;
}
ostream& operator<<(ostream& out, const Apartment& apartment)
{
    out << "ID: " << apartment.id << endl;
    out << "Номер квартири: " << apartment.number << endl;
    out << "Площа: " << apartment.area << endl;
    out << "Поверх: " << apartment.floor << endl;
    out << "Кількість кімнат: " << apartment.rooms << endl;
    out << "Вулиця: " << apartment.street << endl;
    out << "Сонячна сторона: " << (apartment.sunnySide ? "Так" : "Ні") << endl;
    out << "Кутова квартира: " << (apartment.corner ? "Так" : "Ні") << endl;

    return out;
}
bool Apartment::operator==(const Apartment& other) const
{
    return id == other.id &&
           number == other.number &&
           area == other.area &&
           floor == other.floor &&
           rooms == other.rooms &&
           street == other.street &&
           sunnySide == other.sunnySide &&
           corner == other.corner;
}
