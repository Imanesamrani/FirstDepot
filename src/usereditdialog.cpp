// usereditdialog.cpp
#include "usereditdialog.h"
#include "ui_usereditdialog.h"
#include "passwordhasher.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

UserEditDialog::UserEditDialog(QWidget *parent, User *user) :
    QDialog(parent),
    ui(new Ui::UserEditDialog),
    editingUser(user),
    isEditMode(user != nullptr)
{
    ui->setupUi(this);

    // Configuration des validateurs
    QRegularExpression emailRegex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    ui->emailEdit->setValidator(new QRegularExpressionValidator(emailRegex, this));

    // Remplir les rôles
    ui->roleComboBox->addItems({"Admin", "Team Lead", "Membre"});

    if (isEditMode) {
        setWindowTitle("Modifier l'utilisateur");
        populateFields();
        // En mode édition, on peut changer le mot de passe mais ce n'est pas obligatoire
        ui->passwordEdit->setPlaceholderText("Laisser vide pour ne pas changer");
        ui->confirmPasswordEdit->setPlaceholderText("Laisser vide pour ne pas changer");
    } else {
        setWindowTitle("Nouvel utilisateur");
    }

    connect(ui->saveButton, &QPushButton::clicked, this, &UserEditDialog::onSaveClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &UserEditDialog::onCancelClicked);
}

UserEditDialog::~UserEditDialog() {
    delete ui;
}

void UserEditDialog::populateFields() {
    if (!editingUser) return;

    ui->nomEdit->setText(editingUser->getNom());
    ui->prenomEdit->setText(editingUser->getPrenom());
    ui->emailEdit->setText(editingUser->getEmail());
    ui->roleComboBox->setCurrentText(editingUser->getRole());
}

void UserEditDialog::onSaveClicked() {
    if (!validateForm()) return;

    QString nom = ui->nomEdit->text().trimmed();
    QString prenom = ui->prenomEdit->text().trimmed();
    QString email = ui->emailEdit->text().trimmed();
    QString role = ui->roleComboBox->currentText();
    QString password = ui->passwordEdit->text();

    bool success = false;

    if (isEditMode) {
        success = User::updateUser(editingUser->getId(), nom, prenom, email, role);

        // Si un nouveau mot de passe est fourni
        if (success && !password.isEmpty()) {
            // Mettre à jour le mot de passe
            QSqlQuery query;
            query.prepare("UPDATE users SET password_hash = :hash WHERE id = :id");
            query.bindValue(":hash", PasswordHasher::hashPassword(password));
            query.bindValue(":id", editingUser->getId());
            success = query.exec();
        }
    } else {
        success = User::createUser(nom, prenom, email, role, password);
    }

    if (success) {
        QMessageBox::information(this, "Succès",
                                 isEditMode ? "Utilisateur modifié avec succès" : "Utilisateur créé avec succès");
        accept();
    } else {
        QMessageBox::critical(this, "Erreur",
                              isEditMode ? "Erreur lors de la modification" : "Erreur lors de la création");
    }
}

void UserEditDialog::onCancelClicked() {
    reject();
}

bool UserEditDialog::validateForm() {
    if (ui->nomEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le nom est obligatoire");
        return false;
    }

    if (ui->prenomEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le prénom est obligatoire");
        return false;
    }

    if (ui->emailEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "L'email est obligatoire");
        return false;
    }

    if (!isEditMode && ui->passwordEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le mot de passe est obligatoire pour un nouvel utilisateur");
        return false;
    }

    if (ui->passwordEdit->text() != ui->confirmPasswordEdit->text()) {
        QMessageBox::warning(this, "Validation", "Les mots de passe ne correspondent pas");
        return false;
    }

    return true;
}
