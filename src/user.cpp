// user.cpp
#include "user.h"
#include "passwordhasher.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

User::User() : id(-1) {}

User::User(int id, const QString &nom, const QString &prenom, const QString &email,
           const QString &role, const QString &createdAt)
    : id(id), nom(nom), prenom(prenom), email(email), role(role), createdAt(createdAt) {}

bool User::createUser(const QString &nom, const QString &prenom,
                      const QString &email, const QString &role,
                      const QString &password) {
    QSqlQuery query;
    query.prepare("INSERT INTO users (nom, prenom, email, role, password_hash) "
                  "VALUES (:nom, :prenom, :email, :role, :password_hash)");

    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":role", role);
    query.bindValue(":password_hash", PasswordHasher::hashPassword(password));

    if (!query.exec()) {
        qDebug() << "Erreur création user:" << query.lastError();
        return false;
    }
    return true;
}

User* User::authenticate(const QString &email, const QString &password) {
    QSqlQuery query;
    query.prepare("SELECT id, nom, prenom, email, role, password_hash, created_at "
                  "FROM users WHERE email = :email");
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        QString storedHash = query.value(5).toString();
        if (PasswordHasher::verifyPassword(password, storedHash)) {
            return new User(query.value(0).toInt(),   // id
                            query.value(1).toString(), // nom
                            query.value(2).toString(), // prenom
                            query.value(3).toString(), // email
                            query.value(4).toString(), // role
                            query.value(6).toString());// created_at
        }
    }
    return nullptr;
}

QList<User> User::getAllUsers() {
    QList<User> users;
    QSqlQuery query("SELECT id, nom, prenom, email, role, created_at FROM users ORDER BY nom, prenom");

    while (query.next()) {
        users.append(User(query.value(0).toInt(),
                          query.value(1).toString(),
                          query.value(2).toString(),
                          query.value(3).toString(),
                          query.value(4).toString(),
                          query.value(5).toString()));
    }
    return users;
}

bool User::updateUser(int id, const QString &nom, const QString &prenom,
                      const QString &email, const QString &role) {
    QSqlQuery query;
    query.prepare("UPDATE users SET nom = :nom, prenom = :prenom, "
                  "email = :email, role = :role WHERE id = :id");

    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":role", role);
    query.bindValue(":id", id);

    return query.exec();
}

bool User::deleteUser(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM users WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

User* User::getUserById(int id) {
    QSqlQuery query;
    query.prepare("SELECT id, nom, prenom, email, role, created_at "
                  "FROM users WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return new User(query.value(0).toInt(),
                        query.value(1).toString(),
                        query.value(2).toString(),
                        query.value(3).toString(),
                        query.value(4).toString(),
                        query.value(5).toString());
    }
    return nullptr;
}
