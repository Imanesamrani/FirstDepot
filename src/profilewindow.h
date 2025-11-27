// profilewindow.h
#ifndef PROFILEWINDOW_H
#define PROFILEWINDOW_H

#include <QMainWindow>
#include "user.h"

namespace Ui {
class ProfileWindow;
}

class ProfileWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ProfileWindow(User *user, QWidget *parent = nullptr);
    ~ProfileWindow();

private slots:
    void onSaveProfileClicked();
    void onChangePasswordClicked();

private:
    Ui::ProfileWindow *ui;
    User *currentUser;
    void populateProfile();
};

#endif // PROFILEWINDOW_H
