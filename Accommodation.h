#ifndef PR_1_ACCOMMODATION_H
#define PR_1_ACCOMMODATION_H

#include <string>
using namespace std;

class Accommodation
{
protected:
    int id;
    int number;
    int floor;
    int rooms;
    string street;

    void input(istream& in);
    void output(ostream& out) const;

public:
    Accommodation();

    Accommodation(int id, int number, int floor,
                  int rooms, string street);

    Accommodation(const Accommodation& other);

    virtual ~Accommodation();

    virtual string getType() const = 0;
    int getId() const;
    int getNumber() const;
    int getFloor() const;
    int getRooms() const;
    string getStreet() const;

    bool operator==(const Accommodation& other) const;
};
#endif //PR_1_ACCOMMODATION_H
