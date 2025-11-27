// userslistwindow.cpp
#include "userslistwindow.h"
#include "ui_userslistwindow.h"
#include "usereditdialog.h"
#include <QMessageBox>
#include <QSqlQuery>

UsersListWindow::UsersListWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::UsersListWindow),
    usersModel(new QStandardItemModel(this))
{
    ui->setupUi(this);
    setWindowTitle("Gestion des Utilisateurs");

    setupTable();
    refreshUsersList();

    // Connexions
    connect(ui->refreshButton, &QPushButton::clicked, this, &UsersListWindow::refreshUsersList);
    connect(ui->addButton, &QPushButton::clicked, this, &UsersListWindow::onAddUserClicked);
    connect(ui->editButton, &QPushButton::clicked, this, &UsersListWindow::onEditUserClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &UsersListWindow::onDeleteUserClicked);
    connect(ui->usersTableView, &QTableView::doubleClicked, this, &UsersListWindow::onUserDoubleClicked);
}

UsersListWindow::~UsersListWindow() {
    delete ui;
}

void UsersListWindow::setupTable() {
    usersModel->setHorizontalHeaderLabels({"ID", "Nom", "Prénom", "Email", "Rôle", "Date Création"});
    ui->usersTableView->setModel(usersModel);
    ui->usersTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->usersTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->usersTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Masquer la colonne ID
    ui->usersTableView->hideColumn(0);
}

void UsersListWindow::refreshUsersList() {
    usersModel->removeRows(0, usersModel->rowCount());

    QList<User> users = User::getAllUsers();
    for (const User &user : users) {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(QString::number(user.getId())));
        row.append(new QStandardItem(user.getNom()));
        row.append(new QStandardItem(user.getPrenom()));
        row.append(new QStandardItem(user.getEmail()));
        row.append(new QStandardItem(user.getRole()));
        row.append(new QStandardItem(user.getCreatedAt()));

        usersModel->appendRow(row);
    }
}

void UsersListWindow::onAddUserClicked() {
    UserEditDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        refreshUsersList();
    }
}

void UsersListWindow::onEditUserClicked() {
    QModelIndexList selected = ui->usersTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Aucune sélection", "Veuillez sélectionner un utilisateur à modifier");
        return;
    }

    int userId = usersModel->item(selected.first().row(), 0)->text().toInt();
    User *user = User::getUserById(userId);

    if (user) {
        UserEditDialog dialog(this, user);
        if (dialog.exec() == QDialog::Accepted) {
            refreshUsersList();
        }
        delete user;
    }
}

void UsersListWindow::onDeleteUserClicked() {
    QModelIndexList selected = ui->usersTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Aucune sélection", "Veuillez sélectionner un utilisateur à supprimer");
        return;
    }

    int userId = usersModel->item(selected.first().row(), 0)->text().toInt();
    QString userName = usersModel->item(selected.first().row(), 1)->text();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmation",
                                                              QString("Êtes-vous sûr de vouloir supprimer l'utilisateur %1 ?").arg(userName),
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (User::deleteUser(userId)) {
            QMessageBox::information(this, "Succès", "Utilisateur supprimé avec succès");
            refreshUsersList();
        } else {
            QMessageBox::critical(this, "Erreur", "Erreur lors de la suppression de l'utilisateur");
        }
    }
}

void UsersListWindow::onUserDoubleClicked(const QModelIndex &index) {
    onEditUserClicked();
}
