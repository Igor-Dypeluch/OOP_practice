#ifndef PR_1_APARTMENT_H
#define PR_1_APARTMENT_H

#include <string>
#include <iostream>
#include "Accommodation.h"
using namespace std;

class Apartment : public Accommodation
{
private:
    double area;
    bool sunnySide;
    bool corner;

public:
    Apartment();

    Apartment(int id, int number, double area,
              int floor, int rooms, string street,
              bool sunnySide, bool corner);

    Apartment(const Apartment &other);

    ~Apartment() override;

    string getType() const override;
    double getArea() const;
    bool isSunnySide() const;
    bool isCorner() const;

    friend istream& operator>>(istream& in, Apartment& apartment);
    friend ostream& operator<<(ostream& out, const Apartment& apartment);

    bool operator==(const Apartment& other) const;
};

#endif
