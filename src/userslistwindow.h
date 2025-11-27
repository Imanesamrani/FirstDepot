// userslistwindow.h
#ifndef USERSLISTWINDOW_H
#define USERSLISTWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include "user.h"

namespace Ui {
class UsersListWindow;
}

class UsersListWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit UsersListWindow(QWidget *parent = nullptr);
    ~UsersListWindow();

private slots:
    void refreshUsersList();
    void onAddUserClicked();
    void onEditUserClicked();
    void onDeleteUserClicked();
    void onUserDoubleClicked(const QModelIndex &index);

private:
    Ui::UsersListWindow *ui;
    QStandardItemModel *usersModel;
    void setupTable();
};

#endif // USERSLISTWINDOW_H
