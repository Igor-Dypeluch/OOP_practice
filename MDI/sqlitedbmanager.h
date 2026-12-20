#ifndef SQLITEDBMANAGER_H
#define SQLITEDBMANAGER_H

#include <QSqlDatabase>

class Apartment;
class HotelRoom;

class SqliteDBManager
{
public:
    void connectToDataBase();
    void closeDataBase();
    QSqlDatabase getDB() const;
    bool createTables();
    bool inserIntoTable(const Apartment &apartment);
    bool inserIntoTable(const HotelRoom &room);

private:
    QSqlDatabase db;
};

#endif
