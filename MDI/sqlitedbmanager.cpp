#include "sqlitedbmanager.h"
#include "Apartment.h"
#include "HotelRoom.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>
#include <stdexcept>

using namespace std;

static bool checkQuery(bool ok, const QSqlQuery &query)
{
    if (!ok)
        throw runtime_error(query.lastError().text().toStdString());
    return ok;
}

void SqliteDBManager::connectToDataBase()
{
    db = QSqlDatabase::addDatabase("QSQLITE", "mdi");
    db.setDatabaseName("mdi.sqlite");
    if (!db.open())
        throw runtime_error(db.lastError().text().toStdString());
}

void SqliteDBManager::closeDataBase()
{
    const QString name = db.connectionName();
    db.close();
    db = QSqlDatabase();
    if (!name.isEmpty())
        QSqlDatabase::removeDatabase(name);
}

QSqlDatabase SqliteDBManager::getDB() const
{
    return db;
}

bool SqliteDBManager::createTables()
{
    QSqlQuery query(db);
    checkQuery(query.exec("CREATE TABLE IF NOT EXISTS apartments ("
                          "id INTEGER PRIMARY KEY, number INTEGER, floor INTEGER, rooms INTEGER, "
                          "street TEXT, area REAL, sunny_side INTEGER, corner INTEGER)"), query);
    return checkQuery(query.exec("CREATE TABLE IF NOT EXISTS hotel_rooms ("
                                 "id INTEGER PRIMARY KEY, number INTEGER, floor INTEGER, rooms INTEGER, "
                                 "street TEXT, price_per_day REAL, services TEXT)"), query);
}

bool SqliteDBManager::inserIntoTable(const Apartment &apartment)
{
    QSqlQuery query(db);
    checkQuery(query.prepare("INSERT INTO apartments (id, number, floor, rooms, street, area, sunny_side, corner) "
                             "VALUES (?, ?, ?, ?, ?, ?, ?, ?)"), query);

    query.addBindValue(apartment.getId());
    query.addBindValue(apartment.getNumber());
    query.addBindValue(apartment.getFloor());
    query.addBindValue(apartment.getRooms());
    query.addBindValue(QString::fromStdString(apartment.getStreet()));
    query.addBindValue(apartment.getArea());
    query.addBindValue(apartment.isSunnySide() ? 1 : 0);
    query.addBindValue(apartment.isCorner() ? 1 : 0);
    return checkQuery(query.exec(), query);
}

bool SqliteDBManager::inserIntoTable(const HotelRoom &room)
{
    QStringList services;
    for (const string &service : room.getServices())
        services.append(QString::fromStdString(service));

    QSqlQuery query(db);
    checkQuery(query.prepare("INSERT INTO hotel_rooms (id, number, floor, rooms, street, price_per_day, services) "
                             "VALUES (?, ?, ?, ?, ?, ?, ?)"), query);

    query.addBindValue(room.getId());
    query.addBindValue(room.getNumber());
    query.addBindValue(room.getFloor());
    query.addBindValue(room.getRooms());
    query.addBindValue(QString::fromStdString(room.getStreet()));
    query.addBindValue(room.getPricePerDay());
    query.addBindValue(services.join('\n'));
    return checkQuery(query.exec(), query);
}
