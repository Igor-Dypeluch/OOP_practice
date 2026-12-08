#include "Apartment.h"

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