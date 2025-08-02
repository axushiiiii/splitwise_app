#include "dashboardwindow.h"
#include "ui_dashboardwindow.h"
#include "mainwindow.h" // Add this line
#include <QSqlQuery>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QCryptographicHash> // Add this line
#include "userprofile.h"

DashboardWindow::DashboardWindow(int userId, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::DashboardWindow), currentUserId(userId)
{
    ui->setupUi(this);
    setupUI();
    loadUserData();
    createMenuBar(); // Make sure this is called
    refreshGroups();

    connect(ui->createGroupButton, &QPushButton::clicked, this, &DashboardWindow::createNewGroup);
    connect(ui->addExpenseButton, &QPushButton::clicked, this, &DashboardWindow::addExpense);
    connect(ui->showBalancesButton, &QPushButton::clicked, this, &DashboardWindow::showBalances);
    connect(ui->groupsList, &QListWidget::currentRowChanged, this, &DashboardWindow::onGroupSelected);
    connect(ui->simplifyDebtsButton, &QPushButton::clicked, this, &DashboardWindow::simplifyDebts);
}

void DashboardWindow::setupUI()
{
    ui->addExpenseButton->setEnabled(false);
    ui->showBalancesButton->setEnabled(false);
    clearDuesButton = new QPushButton("Clear Dues", this);
    ui->verticalLayout_2->addWidget(clearDuesButton);
    connect(clearDuesButton, &QPushButton::clicked, this, &DashboardWindow::showClearDebtsDialog);
}

void DashboardWindow::createNewGroup()
{
    bool ok;
    QString groupName = QInputDialog::getText(this, "Create Group",
                                              "Enter group name:", QLineEdit::Normal,
                                              "", &ok);
    if (ok && !groupName.isEmpty())
    {
        QSqlQuery query;
        query.prepare("INSERT INTO groups (name, creator_id) VALUES (?, ?)");
        query.addBindValue(groupName);
        query.addBindValue(currentUserId);

        if (query.exec())
        {
            int groupId = query.lastInsertId().toInt();

            // Add creator as member
            query.prepare("INSERT INTO group_members (group_id, user_id) VALUES (?, ?)");
            query.addBindValue(groupId);
            query.addBindValue(currentUserId);

            if (query.exec())
            {
                refreshGroups();
                if (QMessageBox::question(this, "Add Members",
                                          "Do you want to add members to this group?",
                                          QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
                {
                    // Select the newly created group
                    for (int i = 0; i < ui->groupsList->count(); i++)
                    {
                        if (ui->groupsList->item(i)->data(Qt::UserRole).toInt() == groupId)
                        {
                            ui->groupsList->setCurrentRow(i);
                            break;
                        }
                    }
                    addGroupMember(); // Now call addGroupMember
                }
            }
        }
    }
}

void DashboardWindow::addExpense()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
        return;
    int currentGroupId = currentItem->data(Qt::UserRole).toInt();
    AddExpenseDialog dialog(currentGroupId, this);

    if (dialog.exec() == QDialog::Accepted)
    {
        QSqlQuery query;
        QSqlDatabase::database().transaction();

        int payerId = dialog.getPayerId();
        double amount = dialog.getAmount();

        query.prepare("INSERT INTO expenses (group_id, payer_id, amount, description, date) "
                      "VALUES (?, ?, ?, ?, datetime('now'))");
        query.addBindValue(currentGroupId);
        query.addBindValue(payerId);
        query.addBindValue(amount);
        query.addBindValue(dialog.getDescription());

        if (query.exec())
        {
            int expenseId = query.lastInsertId().toInt();
            auto splits = dialog.getSplits();
            bool success = true;

            for (auto it = splits.begin(); it != splits.end(); ++it)
            {
                QSqlQuery splitQuery;
                splitQuery.prepare("INSERT INTO expense_splits (expense_id, user_id, percentage) "
                                   "VALUES (?, ?, ?)");
                splitQuery.addBindValue(expenseId);
                splitQuery.addBindValue(it.key());
                splitQuery.addBindValue(it.value());

                if (!splitQuery.exec())
                {
                    success = false;
                    break;
                }
            }

            if (success)
            {
                QSqlDatabase::database().commit();
                refreshExpenses(currentGroupId);
            }
            else
            {
                QSqlDatabase::database().rollback();
                QMessageBox::warning(this, "Error", "Failed to save expense splits");
            }
        }
        else
        {
            QSqlDatabase::database().rollback();
            QMessageBox::warning(this, "Error", "Failed to add expense");
        }
    }
}

void DashboardWindow::showBalances()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
    {
        QMessageBox::warning(this, "Error", "Please select a group first");
        return;
    }

    int currentGroupId = currentItem->data(Qt::UserRole).toInt();
    QMap<int, QString> userNames;
    QMap<int, double> balances;

    // First get all members
    QSqlQuery memberQuery;
    memberQuery.prepare("SELECT u.id, u.username FROM users u "
                        "JOIN group_members gm ON u.id = gm.user_id "
                        "WHERE gm.group_id = ?");
    memberQuery.addBindValue(currentGroupId);

    if (memberQuery.exec())
    {
        while (memberQuery.next())
        {
            int userId = memberQuery.value(0).toInt();
            userNames[userId] = memberQuery.value(1).toString();
            balances[userId] = 0;
        }
    }

    // Calculate expenses with splits, excluding cleared debts
    QSqlQuery expenseQuery;
    expenseQuery.prepare(
        "SELECT e.payer_id, e.amount, es.user_id, es.percentage "
        "FROM expenses e "
        "JOIN expense_splits es ON e.id = es.expense_id "
        "LEFT JOIN debts d ON (d.group_id = e.group_id AND "
        "((d.from_user = es.user_id AND d.to_user = e.payer_id) OR "
        "(d.to_user = es.user_id AND d.from_user = e.payer_id))) "
        "WHERE e.group_id = ? AND (d.cleared IS NULL OR d.cleared = 0)");
    expenseQuery.addBindValue(currentGroupId);

    if (expenseQuery.exec())
    {
        while (expenseQuery.next())
        {
            int payerId = expenseQuery.value(0).toInt();
            double amount = expenseQuery.value(1).toDouble();
            int userId = expenseQuery.value(2).toInt();
            double percentage = expenseQuery.value(3).toDouble();

            // Calculate share for this split
            double share = amount * (percentage / 100.0);

            // If this is the payer's own share, don't add it to their balance
            if (userId == payerId)
            {
                continue; // Skip adding this share
            }

            // Add what others owe to the payer
            balances[payerId] += share;
            // Subtract what this person owes
            balances[userId] -= share;
        }
    }

    // Show balances
    QString message = "Current Balances:\n\n";
    for (auto it = balances.begin(); it != balances.end(); ++it)
    {
        message += QString("%1: $%2\n")
                       .arg(userNames[it.key()])
                       .arg(it.value(), 0, 'f', 2);
    }

    QMessageBox::information(this, "Group Balances", message);
}

void DashboardWindow::createMenuBar()
{
#ifdef Q_OS_MAC
    // On macOS, get the native menubar
    QMenuBar *menuBar = new QMenuBar(nullptr); // Use nullptr instead of this
#else
    // On other platforms, get the window's menubar
    QMenuBar *menuBar = this->menuBar();
#endif

    QMenu *userMenu = menuBar->addMenu("User");
    QMenu *groupMenu = menuBar->addMenu("Group");

    userMenu->addAction("Profile", this, &DashboardWindow::showUserProfile);
    userMenu->addAction("Export Expenses", this, &DashboardWindow::exportExpenses);
    userMenu->addSeparator();
    deleteAccountAction = userMenu->addAction("Delete Account", this, &DashboardWindow::deleteAccount);
    userMenu->addAction("Logout", this, &DashboardWindow::logout);

    addMemberAction = groupMenu->addAction("Add Member", this, &DashboardWindow::addGroupMember);
    removeMemberAction = groupMenu->addAction("Remove Member", this, &DashboardWindow::removeMember);
    groupMenu->addSeparator();
    deleteGroupAction = groupMenu->addAction("Delete Group", this, &DashboardWindow::deleteGroup);

#ifdef Q_OS_MAC
    menuBar->setNativeMenuBar(true);
#endif

    setMenuBar(menuBar);
}

void DashboardWindow::logout()
{
    // Create a new login window
    MainWindow *loginWindow = new MainWindow();
    loginWindow->show();

    // Close the current dashboard window
    this->close();
}

void DashboardWindow::showUserProfile()
{
    UserProfile profile(currentUserId, this);
    profile.exec();
}

void DashboardWindow::exportExpenses()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Export Expenses", "", "CSV Files (*.csv)");
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly))
    {
        QTextStream stream(&file);
        stream << "Date,Description,Amount,Payer\n";

        QSqlQuery query;
        query.prepare("SELECT date, description, amount, username FROM expenses "
                      "JOIN users ON expenses.payer_id = users.id "
                      "WHERE group_id = ?");
        QListWidgetItem *currentItem = ui->groupsList->currentItem();
        if (!currentItem)
            return;
        query.addBindValue(currentItem->data(Qt::UserRole).toInt());

        if (query.exec())
        {
            while (query.next())
            {
                stream << query.value(0).toString() << ","
                       << query.value(1).toString() << ","
                       << query.value(2).toString() << ","
                       << query.value(3).toString() << "\n";
            }
        }
        file.close();
    }
}

void DashboardWindow::loadUserData()
{
    QSqlQuery query;
    query.prepare("SELECT username, email FROM users WHERE id = ?");
    query.addBindValue(currentUserId);

    if (query.exec() && query.next())
    {
        currentUser = new User(
            currentUserId,
            query.value(0).toString(),
            query.value(1).toString());
    }
}

void DashboardWindow::refreshGroups()
{
    ui->groupsList->clear();
    QSqlQuery query;
    query.prepare("SELECT g.id, g.name FROM groups g "
                  "JOIN group_members gm ON g.id = gm.group_id "
                  "WHERE gm.user_id = ?");
    query.addBindValue(currentUserId);

    if (query.exec())
    {
        while (query.next())
        {
            QListWidgetItem *item = new QListWidgetItem(query.value(1).toString());
            item->setData(Qt::UserRole, query.value(0).toInt());
            ui->groupsList->addItem(item);
        }
    }
}

void DashboardWindow::addGroupMember()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
    {
        QMessageBox::warning(this, "Error", "Please select a group first");
        return;
    }
    int groupId = currentItem->data(Qt::UserRole).toInt();

    QDialog dialog(this);
    dialog.setWindowTitle("Add Members");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLineEdit *searchBox = new QLineEdit(&dialog);
    searchBox->setPlaceholderText("Search users...");
    layout->addWidget(searchBox);

    QListWidget *userList = new QListWidget(&dialog);
    layout->addWidget(userList);

    // Load all users except current members
    QSqlQuery query;
    query.prepare("SELECT id, email FROM users WHERE id NOT IN "
                  "(SELECT user_id FROM group_members WHERE group_id = ?)");
    query.addBindValue(groupId);

    if (query.exec())
    {
        while (query.next())
        {
            QListWidgetItem *item = new QListWidgetItem(query.value(1).toString());
            item->setData(Qt::UserRole, query.value(0));
            item->setCheckState(Qt::Unchecked);
            userList->addItem(item);
        }
    }

    // Add filter functionality
    connect(searchBox, &QLineEdit::textChanged, [userList](const QString &text)
            {
        for(int i = 0; i < userList->count(); i++) {
            QListWidgetItem* item = userList->item(i);
            item->setHidden(!item->text().contains(text, Qt::CaseInsensitive));
        } });

    QPushButton *addButton = new QPushButton("Add Selected Members", &dialog);
    layout->addWidget(addButton);

    connect(addButton, &QPushButton::clicked, [this, &dialog, userList, groupId]()
            {
        for(int i = 0; i < userList->count(); i++) {
            QListWidgetItem* item = userList->item(i);
            if(item->checkState() == Qt::Checked) {
                QSqlQuery insertQuery;
                insertQuery.prepare("INSERT INTO group_members (group_id, user_id) VALUES (?, ?)");
                insertQuery.addBindValue(groupId);
                insertQuery.addBindValue(item->data(Qt::UserRole).toInt());
                insertQuery.exec();
            }
        }
        dialog.accept();
        refreshGroups(); });

    dialog.exec();
}

void DashboardWindow::removeMember()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
    {
        QMessageBox::warning(this, "Error", "Please select a group first");
        return;
    }

    int groupId = currentItem->data(Qt::UserRole).toInt();

    // Get list of members
    QMap<int, QString> members;
    QSqlQuery memberQuery;
    memberQuery.prepare("SELECT u.id, u.username FROM users u "
                        "JOIN group_members gm ON u.id = gm.user_id "
                        "WHERE gm.group_id = ?");
    memberQuery.addBindValue(groupId);

    if (memberQuery.exec())
    {
        while (memberQuery.next())
        {
            members[memberQuery.value(0).toInt()] = memberQuery.value(1).toString();
        }
    }

    if (members.isEmpty())
    {
        QMessageBox::information(this, "Info", "No members to remove");
        return;
    }

    // Create list of member names for dialog
    QStringList items;
    for (auto it = members.begin(); it != members.end(); ++it)
    {
        if (it.key() != currentUserId)
        { // Don't allow removing self
            items << it.value();
        }
    }

    if (items.isEmpty())
    {
        QMessageBox::information(this, "Info", "No other members to remove");
        return;
    }

    bool ok;
    QString selectedName = QInputDialog::getItem(this, "Remove Member",
                                                 "Select member to remove:", items, 0, false, &ok);

    if (ok && !selectedName.isEmpty())
    {
        // Find user ID for selected name
        int selectedUserId = members.key(selectedName);

        QSqlQuery removeQuery;
        removeQuery.prepare("DELETE FROM group_members WHERE group_id = ? AND user_id = ?");
        removeQuery.addBindValue(groupId);
        removeQuery.addBindValue(selectedUserId);

        if (removeQuery.exec())
        {
            QMessageBox::information(this, "Success", "Member removed successfully!");
            refreshGroups();
        }
        else
        {
            QMessageBox::warning(this, "Error", "Failed to remove member");
        }
    }
}

void DashboardWindow::refreshExpenses(int groupId)
{
    ui->expensesList->clear();
    QSqlQuery query;
    query.prepare("SELECT e.date, e.description, e.amount, u.username "
                  "FROM expenses e "
                  "JOIN users u ON e.payer_id = u.id "
                  "WHERE e.group_id = ? "
                  "ORDER BY e.date DESC");
    query.addBindValue(groupId);

    if (query.exec())
    {
        while (query.next())
        {
            QString text = QString("%1 - %2 paid $%3 for %4")
                               .arg(query.value(0).toDateTime().toString("dd/MM/yyyy"))
                               .arg(query.value(3).toString())
                               .arg(query.value(2).toDouble(), 0, 'f', 2)
                               .arg(query.value(1).toString());
            ui->expensesList->addItem(text);
        }
    }
}

void DashboardWindow::onGroupSelected(int index)
{
    bool hasSelection = (index >= 0);

    // Enable/disable group-specific actions
    addMemberAction->setEnabled(hasSelection);
    removeMemberAction->setEnabled(hasSelection);
    deleteGroupAction->setEnabled(hasSelection); // Add this line

    if (hasSelection)
    {
        int groupId = ui->groupsList->currentItem()->data(Qt::UserRole).toInt();
        ui->addExpenseButton->setEnabled(true);
        ui->showBalancesButton->setEnabled(true);
        refreshExpenses(groupId);
    }
    else
    {
        ui->addExpenseButton->setEnabled(false);
        ui->showBalancesButton->setEnabled(false);
        ui->expensesList->clear();
    }
}

void DashboardWindow::simplifyDebts()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
        return;

    int currentGroupId = currentItem->data(Qt::UserRole).toInt();
    QMap<int, QString> userNames;
    QMap<int, double> balances;

    // Get user names and initialize balances
    QSqlQuery memberQuery;
    memberQuery.prepare("SELECT u.id, u.username FROM users u "
                        "JOIN group_members gm ON u.id = gm.user_id "
                        "WHERE gm.group_id = ?");
    memberQuery.addBindValue(currentGroupId);

    if (memberQuery.exec())
    {
        while (memberQuery.next())
        {
            int userId = memberQuery.value(0).toInt();
            userNames[userId] = memberQuery.value(1).toString();
            balances[userId] = 0;
        }
    }

    // Calculate balances with splits, excluding cleared debts
    QSqlQuery expenseQuery;
    expenseQuery.prepare(
        "SELECT e.payer_id, e.amount, es.user_id, es.percentage "
        "FROM expenses e "
        "JOIN expense_splits es ON e.id = es.expense_id "
        "LEFT JOIN debts d ON (d.group_id = e.group_id AND "
        "((d.from_user = es.user_id AND d.to_user = e.payer_id) OR "
        "(d.to_user = es.user_id AND d.from_user = e.payer_id))) "
        "WHERE e.group_id = ? AND (d.cleared IS NULL OR d.cleared = 0)");
    expenseQuery.addBindValue(currentGroupId);

    if (expenseQuery.exec())
    {
        while (expenseQuery.next())
        {
            int payerId = expenseQuery.value(0).toInt();
            double amount = expenseQuery.value(1).toDouble();
            int userId = expenseQuery.value(2).toInt();
            double percentage = expenseQuery.value(3).toDouble();

            if (payerId == userId)
            {
                balances[payerId] += amount;
            }

            double share = amount * (percentage / 100.0);
            balances[userId] -= share;
        }
    }

    // Calculate settlements
    auto settlements = BalanceCalculator::calculateSettlements(balances);

    // Show simplified debts
    QString message = "Simplified Settlements:\n\n";
    for (const auto &settlement : settlements)
    {
        message += QString("%1 should pay %2: $%3\n")
                       .arg(userNames[settlement.fromUser])
                       .arg(userNames[settlement.toUser])
                       .arg(settlement.amount, 0, 'f', 2);
    }

    QMessageBox::information(this, "Simplified Debts", message);
}

void DashboardWindow::deleteGroup()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
    {
        QMessageBox::warning(this, "Error", "Please select a group first");
        return;
    }

    int groupId = currentItem->data(Qt::UserRole).toInt();

    // Check if user is the creator of the group
    QSqlQuery creatorCheck;
    creatorCheck.prepare("SELECT creator_id FROM groups WHERE id = ?");
    creatorCheck.addBindValue(groupId);

    if (creatorCheck.exec() && creatorCheck.next())
    {
        int creatorId = creatorCheck.value(0).toInt();
        if (creatorId != currentUserId)
        {
            QMessageBox::warning(this, "Error", "Only the group creator can delete the group");
            return;
        }
    }

    // Confirm deletion
    if (QMessageBox::question(this, "Delete Group",
                              "Are you sure you want to delete this group? This will remove all expenses and member data.",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::No)
    {
        return;
    }

    // Delete group data in correct order (due to foreign key constraints)
    QSqlQuery deleteQuery;

    // First delete expenses
    deleteQuery.prepare("DELETE FROM expenses WHERE group_id = ?");
    deleteQuery.addBindValue(groupId);
    if (!deleteQuery.exec())
    {
        QMessageBox::warning(this, "Error", "Failed to delete group expenses");
        return;
    }

    // Then delete group members
    deleteQuery.prepare("DELETE FROM group_members WHERE group_id = ?");
    deleteQuery.addBindValue(groupId);
    if (!deleteQuery.exec())
    {
        QMessageBox::warning(this, "Error", "Failed to delete group members");
        return;
    }

    // Finally delete the group itself
    deleteQuery.prepare("DELETE FROM groups WHERE id = ?");
    deleteQuery.addBindValue(groupId);
    if (deleteQuery.exec())
    {
        QMessageBox::information(this, "Success", "Group deleted successfully");
        refreshGroups();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Failed to delete group");
    }
}

void DashboardWindow::deleteAccount()
{
    // Get user's email first
    QString userEmail;
    QSqlQuery emailQuery;
    emailQuery.prepare("SELECT email FROM users WHERE id = ?");
    emailQuery.addBindValue(currentUserId);
    if (emailQuery.exec() && emailQuery.next())
    {
        userEmail = emailQuery.value(0).toString();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Could not verify user information");
        return;
    }

    // Verify email and password
    bool ok;
    QString emailVerification = QInputDialog::getText(this, "Verify Email",
                                                      "Please enter your email:",
                                                      QLineEdit::Normal,
                                                      "", &ok);
    if (!ok || emailVerification.isEmpty())
        return;

    if (emailVerification != userEmail)
    {
        QMessageBox::warning(this, "Error", "Email verification failed");
        return;
    }

    QString password = QInputDialog::getText(this, "Verify Password",
                                             "Please enter your password:",
                                             QLineEdit::Password,
                                             "", &ok);
    if (!ok || password.isEmpty())
        return;

    // Verify password
    QSqlQuery verifyQuery;
    verifyQuery.prepare("SELECT 1 FROM users WHERE id = ? AND password = ?");
    verifyQuery.addBindValue(currentUserId);
    verifyQuery.addBindValue(QString(QCryptographicHash::hash(password.toUtf8(),
                                                              QCryptographicHash::Sha256)
                                         .toHex()));

    if (!verifyQuery.exec() || !verifyQuery.next())
    {
        QMessageBox::warning(this, "Error", "Password verification failed");
        return;
    }

    // Final confirmation
    if (QMessageBox::question(this, "Confirm Deletion",
                              "Are you sure you want to delete your account?\n"
                              "This action cannot be undone and will delete all your data.",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::No)
    {
        return;
    }

    // Begin transaction for atomic deletion
    QSqlDatabase::database().transaction();

    bool success = true;
    QSqlQuery deleteQuery;

    // Delete user's expenses
    deleteQuery.prepare("DELETE FROM expenses WHERE payer_id = ?");
    deleteQuery.addBindValue(currentUserId);
    if (!deleteQuery.exec())
        success = false;

    // Delete user's group memberships
    deleteQuery.prepare("DELETE FROM group_members WHERE user_id = ?");
    deleteQuery.addBindValue(currentUserId);
    if (!deleteQuery.exec())
        success = false;

    // Delete groups created by user (and related data)
    deleteQuery.prepare("SELECT id FROM groups WHERE creator_id = ?");
    deleteQuery.addBindValue(currentUserId);
    if (deleteQuery.exec())
    {
        while (deleteQuery.next())
        {
            int groupId = deleteQuery.value(0).toInt();

            QSqlQuery groupDeleteQuery;
            // Delete group expenses
            groupDeleteQuery.prepare("DELETE FROM expenses WHERE group_id = ?");
            groupDeleteQuery.addBindValue(groupId);
            if (!groupDeleteQuery.exec())
                success = false;

            // Delete group members
            groupDeleteQuery.prepare("DELETE FROM group_members WHERE group_id = ?");
            groupDeleteQuery.addBindValue(groupId);
            if (!groupDeleteQuery.exec())
                success = false;

            // Delete group
            groupDeleteQuery.prepare("DELETE FROM groups WHERE id = ?");
            groupDeleteQuery.addBindValue(groupId);
            if (!groupDeleteQuery.exec())
                success = false;
        }
    }

    // Finally delete user
    deleteQuery.prepare("DELETE FROM users WHERE id = ?");
    deleteQuery.addBindValue(currentUserId);
    if (!deleteQuery.exec())
        success = false;

    if (success)
    {
        QSqlDatabase::database().commit();
        QMessageBox::information(this, "Success", "Account deleted successfully");
        logout(); // Return to login screen
    }
    else
    {
        QSqlDatabase::database().rollback();
        QMessageBox::warning(this, "Error", "Failed to delete account");
    }
}

void DashboardWindow::showClearDebtsDialog()
{
    QListWidgetItem *currentItem = ui->groupsList->currentItem();
    if (!currentItem)
    {
        QMessageBox::warning(this, "Error", "Please select a group first");
        return;
    }
    int currentGroupId = currentItem->data(Qt::UserRole).toInt();

    // Calculate current debts
    QMap<int, QString> userNames;
    QMap<int, double> balances;

    // Get all members and their names
    QSqlQuery memberQuery;
    memberQuery.prepare("SELECT u.id, u.username FROM users u "
                        "JOIN group_members gm ON u.id = gm.user_id "
                        "WHERE gm.group_id = ?");
    memberQuery.addBindValue(currentGroupId);

    if (memberQuery.exec())
    {
        while (memberQuery.next())
        {
            int userId = memberQuery.value(0).toInt();
            userNames[userId] = memberQuery.value(1).toString();
            balances[userId] = 0;
        }
    }

    // Calculate current balances
    QSqlQuery expenseQuery;
    expenseQuery.prepare(
        "SELECT e.payer_id, e.amount, es.user_id, es.percentage "
        "FROM expenses e "
        "JOIN expense_splits es ON e.id = es.expense_id "
        "LEFT JOIN debts d ON (d.group_id = e.group_id AND "
        "((d.from_user = es.user_id AND d.to_user = e.payer_id) OR "
        "(d.to_user = es.user_id AND d.from_user = e.payer_id))) "
        "WHERE e.group_id = ? AND (d.cleared IS NULL OR d.cleared = 0)");
    expenseQuery.addBindValue(currentGroupId);

    if (expenseQuery.exec())
    {
        while (expenseQuery.next())
        {
            int payerId = expenseQuery.value(0).toInt();
            double amount = expenseQuery.value(1).toDouble();
            int userId = expenseQuery.value(2).toInt();
            double percentage = expenseQuery.value(3).toDouble();

            if (payerId == userId)
            {
                balances[payerId] += amount;
            }
            double share = amount * (percentage / 100.0);
            balances[userId] -= share;
        }
    }

    // Create and show the dialog
    QDialog dialog(this);
    dialog.setWindowTitle("Clear Your Dues");
    dialog.setMinimumWidth(400);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    // Add info label
    QLabel *infoLabel = new QLabel("Your pending dues (check to mark as settled):");
    layout->addWidget(infoLabel);

    // Create debts list
    QListWidget *debtsList = new QListWidget(&dialog);
    layout->addWidget(debtsList);

    // Generate simplified debt settlements
    auto settlements = BalanceCalculator::calculateSettlements(balances);

    // Insert new debts or update existing ones
    QSqlQuery insertQuery;
    insertQuery.prepare(
        "INSERT OR REPLACE INTO debts (group_id, from_user, to_user, amount, cleared) "
        "VALUES (?, ?, ?, ?, 0)");

    for (const auto &settlement : settlements)
    {
        // Only show debts where current user is the payer
        if (settlement.fromUser == currentUserId)
        {
            insertQuery.addBindValue(currentGroupId);
            insertQuery.addBindValue(settlement.fromUser);
            insertQuery.addBindValue(settlement.toUser);
            insertQuery.addBindValue(settlement.amount);
            insertQuery.exec();

            QListWidgetItem *item = new QListWidgetItem;
            item->setText(QString("You owe %1: $%2")
                              .arg(userNames[settlement.toUser])
                              .arg(settlement.amount, 0, 'f', 2));
            item->setCheckState(Qt::Unchecked);
            item->setData(Qt::UserRole, insertQuery.lastInsertId());
            debtsList->addItem(item);
        }
    }

    // Add buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    QPushButton *clearSelectedButton = new QPushButton("Mark Selected as Paid");
    QPushButton *closeButton = new QPushButton("Close");
    buttonLayout->addWidget(clearSelectedButton);
    buttonLayout->addWidget(closeButton);
    layout->addLayout(buttonLayout);

    // Connect buttons
    connect(clearSelectedButton, &QPushButton::clicked, [&]()
            {
        bool anyCleared = false;
        for (int i = 0; i < debtsList->count(); i++) {
            QListWidgetItem *item = debtsList->item(i);
            if (item->checkState() == Qt::Checked) {
                QSqlQuery updateQuery;
                updateQuery.prepare("UPDATE debts SET cleared = 1 WHERE id = ?");
                updateQuery.addBindValue(item->data(Qt::UserRole).toInt());
                if (updateQuery.exec()) {
                    anyCleared = true;
                    item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
                    item->setForeground(Qt::gray);
                }
            }
        }
        if (anyCleared) {
            QMessageBox::information(&dialog, "Success", "Selected dues have been marked as paid!");
        } });

    connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);

    dialog.exec();
}

QString DashboardWindow::getUserName(int userId)
{
    QSqlQuery query;
    query.prepare("SELECT username FROM users WHERE id = ?");
    query.addBindValue(userId);
    if (query.exec() && query.next())
    {
        return query.value(0).toString();
    }
    return QString("Unknown User");
}

DashboardWindow::~DashboardWindow()
{
    delete ui;
}