// database.h
#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

class Database {
public:
    static bool connect();
    static void initDatabase();

private:
    static void createTables();
};

#endif // DATABASE_H
