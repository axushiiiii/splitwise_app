#ifndef GROUP_H
#define GROUP_H

#include <QString>
#include <QVector>
#include "User.h" // Changed from "user.h" to "User.h"
#include <QDateTime>
class Group
{
public:
    Group(int id, const QString &name);

    int getId() const { return id; }
    QString getName() const { return name; }
    void addMember(User *user);
    void addExpense(int payerId, double amount, const QString &description);
    QVector<User *> getMembers() const { return members; }

private:
    int id;
    QString name;
    QVector<User *> members;
    struct Expense
    {
        int payerId;
        double amount;
        QString description;
        QDateTime date;
    };
    QVector<Expense> expenses;
};

#endif // GROUP_H