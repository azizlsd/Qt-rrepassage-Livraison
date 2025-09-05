#include "connection.h"
#include <QDebug>
#include <QSqlError>
#include <QSqlDatabase>

Connection::Connection() {}

bool Connection::createConnection()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");

    // connection directe via EZCONNECT
    db.setDatabaseName(
        "Driver={Oracle in XE};"   // Nom exact du driver ODBC pour Oracle XE
        "Dbq=localhost:1521/XE;"  // Adresse et service Oracle XE
        "Uid=Aziz;"               // Nom d'utilisateur Oracle
        "Pwd=esprit25;"           // Mot de passe
        );

    if (db.open()) {
        qDebug() << "connection réussie !";
        return true;
    } else {
        qDebug() << "connection échouée : " << db.lastError().text();
        return false;
    }
}

void Connection::fermerConnection()
{
    QSqlDatabase db = QSqlDatabase::database();
    db.close();
}
