// loginwindow.cpp
#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "mainwindow.h" // La fenêtre principale après connexion

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    setWindowTitle("Connexion - Gestion de Projets");

    // Connexions des signaux
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui->registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);

    // Masquer le mot de passe
    ui->passwordEdit->setEchoMode(QLineEdit::Password);
}

LoginWindow::~LoginWindow() {
    delete ui;
}

void LoginWindow::onLoginClicked() {
    QString email = ui->emailEdit->text().trimmed();
    QString password = ui->passwordEdit->text();

    // Validation
    if (email.isEmpty() || password.isEmpty()) {
        showError("Veuillez remplir tous les champs");
        return;
    }

    User *user = User::authenticate(email, password);
    if (user) {
        showSuccess("Connexion réussie!");

        // Ouvrir la fenêtre principale
        MainWindow *mainWindow = new MainWindow(user);
        mainWindow->show();
        this->close();

        delete user;
    } else {
        showError("Email ou mot de passe incorrect");
    }
}

void LoginWindow::onRegisterClicked() {
    // Ici on pourrait ouvrir une fenêtre d'inscription
    // Pour l'instant, création simple
    QString email = ui->emailEdit->text().trimmed();
    QString password = ui->passwordEdit->text();

    if (email.isEmpty() || password.isEmpty()) {
        showError("Veuillez remplir tous les champs");
        return;
    }

    if (User::createUser("Nouveau", "Utilisateur", email, "Membre", password)) {
        showSuccess("Utilisateur créé avec succès! Vous pouvez maintenant vous connecter.");
    } else {
        showError("Erreur lors de la création de l'utilisateur");
    }
}

void LoginWindow::showError(const QString &message) {
    ui->statusLabel->setStyleSheet("color: red;");
    ui->statusLabel->setText(message);
}

void LoginWindow::showSuccess(const QString &message) {
    ui->statusLabel->setStyleSheet("color: green;");
    ui->statusLabel->setText(message);
}
