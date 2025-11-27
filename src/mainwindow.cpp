// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "userslistwindow.h"
#include "profilewindow.h"
#include "loginwindow.h"
#include <QVBoxLayout>

MainWindow::MainWindow(User *user, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUser(user)
{
    ui->setupUi(this);
    setWindowTitle("Gestion de Projets - " + user->getPrenom() + " " + user->getNom());

    // Créer le widget empilé
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    setupNavigation();

    // Afficher la page par défaut
    showUsersManagement();
}

MainWindow::~MainWindow() {
    delete ui;
    delete currentUser;
}

void MainWindow::setupNavigation() {
    // Configuration de la barre d'outils
    ui->mainToolBar->addAction("Gestion Utilisateurs", this, &MainWindow::onUsersManagementClicked);
    ui->mainToolBar->addAction("Mon Profil", this, &MainWindow::onProfileClicked);
    ui->mainToolBar->addAction("Déconnexion", this, &MainWindow::onLogoutClicked);

    // Afficher le nom de l'utilisateur dans la barre de statut
    ui->statusbar->showMessage("Connecté en tant que: " + currentUser->getPrenom() + " " + currentUser->getNom() + " (" + currentUser->getRole() + ")");
}

void MainWindow::onUsersManagementClicked() {
    showUsersManagement();
}

void MainWindow::onProfileClicked() {
    showProfile();
}

void MainWindow::onLogoutClicked() {
    LoginWindow *loginWindow = new LoginWindow();
    loginWindow->show();
    this->close();
}

void MainWindow::showUsersManagement() {
    // Vérifier les permissions
    if (currentUser->getRole() != "Admin" && currentUser->getRole() != "Team Lead") {
        ui->statusbar->showMessage("Permission insuffisante pour accéder à la gestion des utilisateurs", 5000);
        return;
    }

    UsersListWindow *usersWindow = new UsersListWindow();
    stackedWidget->addWidget(usersWindow);
    stackedWidget->setCurrentWidget(usersWindow);
}

void MainWindow::showProfile() {
    ProfileWindow *profileWindow = new ProfileWindow(currentUser);
    stackedWidget->addWidget(profileWindow);
    stackedWidget->setCurrentWidget(profileWindow);
}
