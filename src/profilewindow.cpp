// profilewindow.cpp
#include "profilewindow.h"
#include "ui_profilewindow.h"
#include "passwordhasher.h"
#include <QMessageBox>

ProfileWindow::ProfileWindow(User *user, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ProfileWindow),
    currentUser(user)
{
    ui->setupUi(this);
    setWindowTitle("Mon Profil");

    populateProfile();

    connect(ui->saveProfileButton, &QPushButton::clicked, this, &ProfileWindow::onSaveProfileClicked);
    connect(ui->changePasswordButton, &QPushButton::clicked, this, &ProfileWindow::onChangePasswordClicked);
}

ProfileWindow::~ProfileWindow() {
    delete ui;
}

void ProfileWindow::populateProfile() {
    if (!currentUser) return;

    ui->nomEdit->setText(currentUser->getNom());
    ui->prenomEdit->setText(currentUser->getPrenom());
    ui->emailEdit->setText(currentUser->getEmail());
    ui->roleLabel->setText(currentUser->getRole());
    ui->createdAtLabel->setText(currentUser->getCreatedAt());
}

void ProfileWindow::onSaveProfileClicked() {
    QString nom = ui->nomEdit->text().trimmed();
    QString prenom = ui->prenomEdit->text().trimmed();
    QString email = ui->emailEdit->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Validation", "Tous les champs sont obligatoires");
        return;
    }

    if (User::updateUser(currentUser->getId(), nom, prenom, email, currentUser->getRole())) {
        QMessageBox::information(this, "Succès", "Profil mis à jour avec succès");
        // Mettre à jour l'objet user
        currentUser->setNom(nom);
        currentUser->setPrenom(prenom);
        currentUser->setEmail(email);
    } else {
        QMessageBox::critical(this, "Erreur", "Erreur lors de la mise à jour du profil");
    }
}

void ProfileWindow::onChangePasswordClicked() {
    QString currentPassword = ui->currentPasswordEdit->text();
    QString newPassword = ui->newPasswordEdit->text();
    QString confirmPassword = ui->confirmPasswordEdit->text();

    if (currentPassword.isEmpty() || newPassword.isEmpty() || confirmPassword.isEmpty()) {
        QMessageBox::warning(this, "Validation", "Tous les champs de mot de passe sont obligatoires");
        return;
    }

    if (newPassword != confirmPassword) {
        QMessageBox::warning(this, "Validation", "Les nouveaux mots de passe ne correspondent pas");
        return;
    }

    // Vérifier l'ancien mot de passe
    User *verifiedUser = User::authenticate(currentUser->getEmail(), currentPassword);
    if (!verifiedUser) {
        QMessageBox::warning(this, "Validation", "Mot de passe actuel incorrect");
        return;
    }
    delete verifiedUser;

    // Mettre à jour le mot de passe
    QSqlQuery query;
    query.prepare("UPDATE users SET password_hash = :hash WHERE id = :id");
    query.bindValue(":hash", PasswordHasher::hashPassword(newPassword));
    query.bindValue(":id", currentUser->getId());

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Mot de passe changé avec succès");
        ui->currentPasswordEdit->clear();
        ui->newPasswordEdit->clear();
        ui->confirmPasswordEdit->clear();
    } else {
        QMessageBox::critical(this, "Erreur", "Erreur lors du changement de mot de passe");
    }
}
