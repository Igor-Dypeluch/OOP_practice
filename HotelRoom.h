#ifndef PR_1_HOTELROOM_H
#define PR_1_HOTELROOM_H
#include <iostream>
#include <string>
#include <vector>
#include "Accommodation.h"

using namespace std;

class HotelRoom : public Accommodation
{
private:
    double pricePerDay;
    vector<string> services;

public:
    HotelRoom();

    HotelRoom(int id, int number, int floor,
              int rooms, string street,
              double pricePerDay, vector<string> services);

    HotelRoom(const HotelRoom& other);

    ~HotelRoom() override;

    string getType() const override;
    double getPricePerDay() const;
    vector<string> getServices() const;

    friend istream& operator>>(istream& in, HotelRoom& room);
    friend ostream& operator<<(ostream& out, const HotelRoom& room);

    bool operator==(const HotelRoom& other) const;
};
#endif //PR_1_HOTELROOM_H
