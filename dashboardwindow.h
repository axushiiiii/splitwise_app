#ifndef DASHBOARDWINDOW_H
#define DASHBOARDWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QFileDialog>
#include <QMenuBar>
#include <QMenu>
#include "User.h" // Update to match actual filename case
#include "addexpensedialog.h"
#include "balancecalculator.h"
#include <QString>
#include <QSqlQuery>

// Forward declarations
class UserProfile;

namespace Ui
{
    class DashboardWindow;
}

class DashboardWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit DashboardWindow(int userId, QWidget *parent = nullptr);
    ~DashboardWindow();

private slots:
    void createNewGroup();
    void addExpense();
    void showBalances();
    void refreshGroups();
    void onGroupSelected(int index);
    void showUserProfile();
    void exportExpenses();
    void addGroupMember();
    void refreshExpenses(int groupId);
    void simplifyDebts();
    void logout();
    void removeMember(); // Add this line
    void deleteGroup();
    void deleteAccount();
    void showClearDebtsDialog();

private:
    Ui::DashboardWindow *ui;
    int currentUserId;
    User *currentUser;
    void loadUserData();
    void setupUI();
    void createMenuBar();
    QString getUserName(int userId);

private:
    // Add these member variables
    QAction *addMemberAction;
    QAction *removeMemberAction;
    QAction *deleteGroupAction;
    QAction *deleteAccountAction;
    QPushButton *clearDuesButton;
};

#endif // DASHBOARDWINDOW_H