#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QLineEdit;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    int pin = 1234;
    int accountNo = 12345;
    int balance = 2000;

    QLabel *titleLabel;
    QLabel *accountLabel;
    QLabel *pinLabel;
    QLabel *messageLabel;

    QLineEdit *accountEdit;
    QLineEdit *pinEdit;

    QPushButton *loginButton;

    void showLogin();
    void showMenu();

private slots:
    void login();
    void checkBalance();
    void deposit();
    void withdraw();
    void exitATM();
};

#endif