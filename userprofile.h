#ifndef USERPROFILE_H
#define USERPROFILE_H

#include <QDialog>
#include <QDateTime>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QLabel>

namespace Ui
{
    class UserProfile;
}

class UserProfile : public QDialog
{
    Q_OBJECT

public:
    explicit UserProfile(int userId, QWidget *parent = nullptr);
    ~UserProfile();

private:
    void setupUI();
    int userId;
    QLabel *userInfoLabel;
};

#endif // USERPROFILE_H