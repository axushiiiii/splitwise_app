/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *loginPage;
    QVBoxLayout *verticalLayout_2;
    QLabel *label;
    QLineEdit *usernameInput;
    QLineEdit *passwordInput;
    QPushButton *loginButton;
    QPushButton *switchToRegisterButton;
    QWidget *registerPage;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_2;
    QLineEdit *regUsernameInput;
    QLineEdit *regEmailInput;
    QLineEdit *regPasswordInput;
    QPushButton *registerButton;
    QPushButton *switchToLoginButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(400, 500);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        verticalLayout_2 = new QVBoxLayout(loginPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        label = new QLabel(loginPage);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(label);

        usernameInput = new QLineEdit(loginPage);
        usernameInput->setObjectName("usernameInput");

        verticalLayout_2->addWidget(usernameInput);

        passwordInput = new QLineEdit(loginPage);
        passwordInput->setObjectName("passwordInput");
        passwordInput->setEchoMode(QLineEdit::Password);

        verticalLayout_2->addWidget(passwordInput);

        loginButton = new QPushButton(loginPage);
        loginButton->setObjectName("loginButton");

        verticalLayout_2->addWidget(loginButton);

        switchToRegisterButton = new QPushButton(loginPage);
        switchToRegisterButton->setObjectName("switchToRegisterButton");

        verticalLayout_2->addWidget(switchToRegisterButton);

        stackedWidget->addWidget(loginPage);
        registerPage = new QWidget();
        registerPage->setObjectName("registerPage");
        verticalLayout_3 = new QVBoxLayout(registerPage);
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_2 = new QLabel(registerPage);
        label_2->setObjectName("label_2");
        label_2->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(label_2);

        regUsernameInput = new QLineEdit(registerPage);
        regUsernameInput->setObjectName("regUsernameInput");

        verticalLayout_3->addWidget(regUsernameInput);

        regEmailInput = new QLineEdit(registerPage);
        regEmailInput->setObjectName("regEmailInput");

        verticalLayout_3->addWidget(regEmailInput);

        regPasswordInput = new QLineEdit(registerPage);
        regPasswordInput->setObjectName("regPasswordInput");
        regPasswordInput->setEchoMode(QLineEdit::Password);

        verticalLayout_3->addWidget(regPasswordInput);

        registerButton = new QPushButton(registerPage);
        registerButton->setObjectName("registerButton");

        verticalLayout_3->addWidget(registerButton);

        switchToLoginButton = new QPushButton(registerPage);
        switchToLoginButton->setObjectName("switchToLoginButton");

        verticalLayout_3->addWidget(switchToLoginButton);

        stackedWidget->addWidget(registerPage);

        verticalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Splitwise Clone", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Login", nullptr));
        usernameInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Username", nullptr));
        passwordInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Password", nullptr));
        loginButton->setText(QCoreApplication::translate("MainWindow", "Login", nullptr));
        switchToRegisterButton->setText(QCoreApplication::translate("MainWindow", "New User? Register", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Register", nullptr));
        regUsernameInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Username", nullptr));
        regEmailInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Email", nullptr));
        regPasswordInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Password", nullptr));
        registerButton->setText(QCoreApplication::translate("MainWindow", "Register", nullptr));
        switchToLoginButton->setText(QCoreApplication::translate("MainWindow", "Already have an account? Login", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
