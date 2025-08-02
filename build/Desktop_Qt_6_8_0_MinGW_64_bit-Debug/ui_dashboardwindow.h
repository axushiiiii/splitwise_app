/********************************************************************************
** Form generated from reading UI file 'dashboardwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DASHBOARDWINDOW_H
#define UI_DASHBOARDWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DashboardWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QWidget *leftPanel;
    QVBoxLayout *verticalLayout;
    QPushButton *createGroupButton;
    QListWidget *groupsList;
    QWidget *rightPanel;
    QVBoxLayout *verticalLayout_2;
    QLabel *groupNameLabel;
    QPushButton *addExpenseButton;
    QListWidget *expensesList;
    QPushButton *showBalancesButton;
    QPushButton *simplifyDebtsButton;

    void setupUi(QMainWindow *DashboardWindow)
    {
        if (DashboardWindow->objectName().isEmpty())
            DashboardWindow->setObjectName("DashboardWindow");
        DashboardWindow->resize(800, 600);
        centralwidget = new QWidget(DashboardWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        leftPanel = new QWidget(centralwidget);
        leftPanel->setObjectName("leftPanel");
        verticalLayout = new QVBoxLayout(leftPanel);
        verticalLayout->setObjectName("verticalLayout");
        createGroupButton = new QPushButton(leftPanel);
        createGroupButton->setObjectName("createGroupButton");

        verticalLayout->addWidget(createGroupButton);

        groupsList = new QListWidget(leftPanel);
        groupsList->setObjectName("groupsList");

        verticalLayout->addWidget(groupsList);


        horizontalLayout->addWidget(leftPanel);

        rightPanel = new QWidget(centralwidget);
        rightPanel->setObjectName("rightPanel");
        verticalLayout_2 = new QVBoxLayout(rightPanel);
        verticalLayout_2->setObjectName("verticalLayout_2");
        groupNameLabel = new QLabel(rightPanel);
        groupNameLabel->setObjectName("groupNameLabel");

        verticalLayout_2->addWidget(groupNameLabel);

        addExpenseButton = new QPushButton(rightPanel);
        addExpenseButton->setObjectName("addExpenseButton");

        verticalLayout_2->addWidget(addExpenseButton);

        expensesList = new QListWidget(rightPanel);
        expensesList->setObjectName("expensesList");

        verticalLayout_2->addWidget(expensesList);

        showBalancesButton = new QPushButton(rightPanel);
        showBalancesButton->setObjectName("showBalancesButton");

        verticalLayout_2->addWidget(showBalancesButton);

        simplifyDebtsButton = new QPushButton(rightPanel);
        simplifyDebtsButton->setObjectName("simplifyDebtsButton");

        verticalLayout_2->addWidget(simplifyDebtsButton);


        horizontalLayout->addWidget(rightPanel);

        DashboardWindow->setCentralWidget(centralwidget);

        retranslateUi(DashboardWindow);

        QMetaObject::connectSlotsByName(DashboardWindow);
    } // setupUi

    void retranslateUi(QMainWindow *DashboardWindow)
    {
        DashboardWindow->setWindowTitle(QCoreApplication::translate("DashboardWindow", "Splitwise - Dashboard", nullptr));
        createGroupButton->setText(QCoreApplication::translate("DashboardWindow", "Create New Group", nullptr));
        groupNameLabel->setText(QCoreApplication::translate("DashboardWindow", "Select a group", nullptr));
        addExpenseButton->setText(QCoreApplication::translate("DashboardWindow", "Add Expense", nullptr));
        showBalancesButton->setText(QCoreApplication::translate("DashboardWindow", "Show Balances", nullptr));
        simplifyDebtsButton->setText(QCoreApplication::translate("DashboardWindow", "Simplify Debts", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DashboardWindow: public Ui_DashboardWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DASHBOARDWINDOW_H
