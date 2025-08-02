#include "Group.h"
#include <QDateTime>

Group::Group(int id, const QString &name)
    : id(id), name(name)
{
}

void Group::addMember(User *user)
{
    if (!members.contains(user))
    {
        members.append(user);
    }
}

void Group::addExpense(int payerId, double amount, const QString &description)
{
    Expense expense;
    expense.payerId = payerId;
    expense.amount = amount;
    expense.description = description;
    expense.date = QDateTime::currentDateTime();
    expenses.append(expense);
}