#include "Apartment.h"

Apartment::Apartment()
    : Accommodation(), area(0), sunnySide(false), corner(false) {}

Apartment::Apartment(int id, int number, double area, int floor, int rooms, string street, bool sunnySide, bool corner)
    : Accommodation(id, number, floor, rooms, street),
      area(area), sunnySide(sunnySide), corner(corner) {}

Apartment::Apartment(const Apartment& other)
    : Accommodation(other), area(other.area), sunnySide(other.sunnySide), corner(other.corner) {}

Apartment::~Apartment() {}

string Apartment::getType() const { return "Квартира"; }
double Apartment::getArea() const { return area; }
bool Apartment::isSunnySide() const { return sunnySide; }
bool Apartment::isCorner() const { return corner; }

istream& operator>>(istream& in, Apartment& apartment) {
    apartment.input(in);

    cout <<"Введіть площу квартири: ";
    in >> apartment.area;

    cout << "Сонячна сторона (1 - так, 0 - ні): ";
    in >> apartment.sunnySide;

    cout << "Кутова квартира (1 - так, 0 - ні): ";
    in >> apartment.corner;

    return in;
}
ostream& operator<<(ostream& out, const Apartment& apartment)
{
    apartment.output(out);
    out << "Площа: " << apartment.area << endl;
    out << "Сонячна сторона: " << (apartment.sunnySide ? "Так" : "Ні") << endl;
    out << "Кутова квартира: " << (apartment.corner ? "Так" : "Ні") << endl;

    return out;
}
bool Apartment::operator==(const Apartment& other) const
{
    return Accommodation::operator==(other) &&
           area == other.area &&
           sunnySide == other.sunnySide &&
           corner == other.corner;
}
