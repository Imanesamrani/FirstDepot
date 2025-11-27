// main.cpp
#include <QApplication>
#include "database.h"
#include "loginwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Configuration de l'application
    app.setApplicationName("Gestion de Projets");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Notre Équipe");

    // Connexion à la base de données
    if (!Database::connect()) {
        return -1;
    }

    // Affichage de la fenêtre de login
    LoginWindow loginWindow;
    loginWindow.show();

    return app.exec();
}
