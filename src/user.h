// user.h
#ifndef USER_H
#define USER_H

#include <QString>
#include <QDate>

class User {
public:
    User();
    User(int id, const QString &nom, const QString &prenom, const QString &email,
         const QString &role, const QString &createdAt);

    // Getters
    int getId() const { return id; }
    QString getNom() const { return nom; }
    QString getPrenom() const { return prenom; }
    QString getEmail() const { return email; }
    QString getRole() const { return role; }
    QString getCreatedAt() const { return createdAt; }

    // Setters
    void setNom(const QString &nom) { this->nom = nom; }
    void setPrenom(const QString &prenom) { this->prenom = prenom; }
    void setEmail(const QString &email) { this->email = email; }
    void setRole(const QString &role) { this->role = role; }

    // Méthodes statiques
    static bool createUser(const QString &nom, const QString &prenom,
                           const QString &email, const QString &role,
                           const QString &password);
    static User* authenticate(const QString &email, const QString &password);
    static QList<User> getAllUsers();
    static bool updateUser(int id, const QString &nom, const QString &prenom,
                           const QString &email, const QString &role);
    static bool deleteUser(int id);
    static User* getUserById(int id);

private:
    int id;
    QString nom;
    QString prenom;
    QString email;
    QString role;
    QString createdAt;
};

#endif // USER_H
