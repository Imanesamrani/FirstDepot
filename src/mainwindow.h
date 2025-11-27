// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "user.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(User *user, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onUsersManagementClicked();
    void onProfileClicked();
    void onLogoutClicked();

private:
    Ui::MainWindow *ui;
    User *currentUser;
    QStackedWidget *stackedWidget;

    void setupNavigation();
    void showUsersManagement();
    void showProfile();
};

#endif // MAINWINDOW_H
