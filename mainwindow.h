#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class DashboardWindow;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleLogin();
    void handleRegistration();
    void switchToRegister();
    void switchToLogin();

private:
    Ui::MainWindow *ui;
    QSqlDatabase db;
    void setupDatabase();
    void initializeUI();
    bool validateInput();
    DashboardWindow* dashboard;
};
#endif // MAINWINDOW_H
