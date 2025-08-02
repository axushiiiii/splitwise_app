#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "dashboardwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupDatabase();
    initializeUI();

    // Connect signals and slots
    connect(ui->loginButton, &QPushButton::clicked, this, &MainWindow::handleLogin);
    connect(ui->registerButton, &QPushButton::clicked, this, &MainWindow::handleRegistration);
    connect(ui->switchToRegisterButton, &QPushButton::clicked, this, &MainWindow::switchToRegister);
    connect(ui->switchToLoginButton, &QPushButton::clicked, this, &MainWindow::switchToLogin);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("splitwise.db");

    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "Could not open database");
        return;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "username TEXT UNIQUE NOT NULL,"
               "email TEXT UNIQUE NOT NULL,"
               "password TEXT NOT NULL)");

    query.exec("CREATE TABLE IF NOT EXISTS groups ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "name TEXT NOT NULL,"
               "creator_id INTEGER,"
               "created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
               "FOREIGN KEY(creator_id) REFERENCES users(id))");

    query.exec("CREATE TABLE IF NOT EXISTS group_members ("
               "group_id INTEGER,"
               "user_id INTEGER,"
               "joined_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
               "FOREIGN KEY(group_id) REFERENCES groups(id),"
               "FOREIGN KEY(user_id) REFERENCES users(id),"
               "PRIMARY KEY(group_id, user_id))");

    query.exec("CREATE TABLE IF NOT EXISTS expenses ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "group_id INTEGER,"
               "payer_id INTEGER,"
               "amount REAL,"
               "description TEXT,"
               "date DATETIME,"
               "FOREIGN KEY(group_id) REFERENCES groups(id),"
               "FOREIGN KEY(payer_id) REFERENCES users(id))");

    query.exec("CREATE TABLE IF NOT EXISTS expense_splits ("
               "expense_id INTEGER,"
               "user_id INTEGER,"
               "percentage REAL,"
               "FOREIGN KEY(expense_id) REFERENCES expenses(id),"
               "FOREIGN KEY(user_id) REFERENCES users(id),"
               "PRIMARY KEY(expense_id, user_id))");

    query.exec("CREATE TABLE IF NOT EXISTS debts ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "group_id INTEGER,"
               "from_user INTEGER,"
               "to_user INTEGER,"
               "amount REAL,"
               "cleared BOOLEAN DEFAULT 0,"
               "created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
               "FOREIGN KEY(group_id) REFERENCES groups(id),"
               "FOREIGN KEY(from_user) REFERENCES users(id),"
               "FOREIGN KEY(to_user) REFERENCES users(id))");
}

void MainWindow::initializeUI()
{
    setWindowTitle("Splitwise");
    ui->stackedWidget->setCurrentIndex(0); // Show login page first
}

void MainWindow::handleLogin()
{
    QString username = ui->usernameInput->text();
    QString password = ui->passwordInput->text();

    QSqlQuery query;
    query.prepare("SELECT id FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex()));

    if (query.exec() && query.next())
    {
        dashboard = new DashboardWindow(query.value(0).toInt(), this);
        dashboard->show();
        this->hide();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Invalid username or password");
    }
}

void MainWindow::handleRegistration()
{
    QString username = ui->regUsernameInput->text();
    QString email = ui->regEmailInput->text();
    QString password = ui->regPasswordInput->text();

    if (username.isEmpty() || email.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please fill all fields");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO users (username, email, password) VALUES (?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(email);
    query.addBindValue(QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex()));

    if (query.exec())
    {
        QMessageBox::information(this, "Success", "Registration successful");
        switchToLogin();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Username or email already exists");
    }
}

void MainWindow::switchToRegister()
{
    ui->stackedWidget->setCurrentIndex(1); // Switch to register page
    ui->regUsernameInput->clear();
    ui->regEmailInput->clear();
    ui->regPasswordInput->clear();
}

void MainWindow::switchToLogin()
{
    ui->stackedWidget->setCurrentIndex(0); // Switch to login page
    ui->usernameInput->clear();
    ui->passwordInput->clear();
}
