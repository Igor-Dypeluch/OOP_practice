#ifndef PR_1_HOTELROOM_H
#define PR_1_HOTELROOM_H
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class HotelRoom
{
private:
    int id;
    int number;
    int floor;
    int rooms;
    string street;
    double pricePerDay;
    vector<string> services;

public:
    HotelRoom();

    HotelRoom(int id, int number, int floor,
              int rooms, string street,
              double pricePerDay, vector<string> services);

    HotelRoom(const HotelRoom& other);

    ~HotelRoom();

    int getId() const;
    int getNumber() const;
    int getFloor() const;
    int getRooms() const;
    string getStreet() const;
    double getPricePerDay() const;
    vector<string> getServices() const;

    friend istream& operator>>(istream& in, HotelRoom& room);
    friend ostream& operator<<(ostream& out, const HotelRoom& room);

    bool operator==(const HotelRoom& other) const;
};
#endif //PR_1_HOTELROOM_H
