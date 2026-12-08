#include "Apartment.h"

int Apartment::getId() const { return id; }
int Apartment::getNumber() const { return number; }
double Apartment::getArea() const { return area; }
int Apartment::getFloor() const { return floor; }
int Apartment::getRooms() const { return rooms; }
string Apartment::getStreet() const { return street; }
bool Apartment::isSunnySide() const { return sunnySide; }
bool Apartment::isCorner() const { return corner; }