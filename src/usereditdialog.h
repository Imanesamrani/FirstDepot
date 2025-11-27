// usereditdialog.h
#ifndef USEREDITDIALOG_H
#define USEREDITDIALOG_H

#include <QDialog>
#include "user.h"

namespace Ui {
class UserEditDialog;
}

class UserEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UserEditDialog(QWidget *parent = nullptr, User *user = nullptr);
    ~UserEditDialog();

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    Ui::UserEditDialog *ui;
    User *editingUser;
    bool isEditMode;
    void populateFields();
    bool validateForm();
};

#endif // USEREDITDIALOG_H
