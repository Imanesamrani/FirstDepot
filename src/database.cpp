// database.cpp
#include "database.h"

bool Database::connect() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("pfe_management.db");

    if (!db.open()) {
        QMessageBox::critical(nullptr, "Erreur Base de données",
                              "Impossible d'ouvrir la base de données: " + db.lastError().text());
        return false;
    }

    qDebug() << "Connexion à SQLite réussie";
    initDatabase();
    return true;
}

void Database::initDatabase() {
    createTables();
}

void Database::createTables() {
    QSqlQuery query;

    // Table users
    QString createUsersTable =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nom VARCHAR(50) NOT NULL, "
        "prenom VARCHAR(50) NOT NULL, "
        "email VARCHAR(100) UNIQUE NOT NULL, "
        "role VARCHAR(20) NOT NULL, "
        "password_hash VARCHAR(255) NOT NULL, "
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)";

    if (!query.exec(createUsersTable)) {
        qDebug() << "Erreur création table users:" << query.lastError();
    }

    // Insertion d'un admin par défaut
    QString checkAdmin = "SELECT COUNT(*) FROM users WHERE role='Admin'";
    if (query.exec(checkAdmin) && query.next() && query.value(0).toInt() == 0) {
        QString insertAdmin =
            "INSERT INTO users (nom, prenom, email, role, password_hash) "
            "VALUES ('Admin', 'System', 'admin@system.com', 'Admin', '"+QCryptographicHash::hash("admin123", QCryptographicHash::Sha256).toHex()+"')";
        query.exec(insertAdmin);
    }
}
