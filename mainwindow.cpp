#include "mainwindow.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("ATM System");
    setFixedSize(500, 500);

    showLogin();
}

MainWindow::~MainWindow()
{
}

void MainWindow::showLogin()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    central->setStyleSheet(
        "QWidget {"
        "background-color: #f2f5f9;"
        "}"

        "QLabel {"
        "color: #1f2937;"
        "font-size: 16px;"
        "}"

        "QLineEdit {"
        "background-color: white;"
        "border: 2px solid #cbd5e1;"
        "border-radius: 8px;"
        "padding: 10px;"
        "font-size: 16px;"
        "}"

        "QPushButton {"
        "background-color: #2563eb;"
        "color: white;"
        "border: none;"
        "border-radius: 8px;"
        "padding: 12px;"
        "font-size: 16px;"
        "font-weight: bold;"
        "}"

        "QPushButton:hover {"
        "background-color: #1d4ed8;"
        "}"
        );

    QVBoxLayout *layout = new QVBoxLayout(central);

    titleLabel = new QLabel("ATM SYSTEM");

    titleLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #1d4ed8;"
        );

    titleLabel->setAlignment(Qt::AlignCenter);

    QLabel *welcomeLabel =
        new QLabel("Welcome! Please login to continue");

    welcomeLabel->setAlignment(Qt::AlignCenter);

    accountLabel = new QLabel("Account Number:");

    accountEdit = new QLineEdit();
    accountEdit->setPlaceholderText("Enter Account Number");

    pinLabel = new QLabel("PIN:");

    pinEdit = new QLineEdit();
    pinEdit->setPlaceholderText("Enter 4-digit PIN");
    pinEdit->setEchoMode(QLineEdit::Password);

    loginButton = new QPushButton("LOGIN");

    messageLabel = new QLabel("");
    messageLabel->setAlignment(Qt::AlignCenter);

    layout->addSpacing(40);
    layout->addWidget(titleLabel);
    layout->addWidget(welcomeLabel);
    layout->addSpacing(30);

    layout->addWidget(accountLabel);
    layout->addWidget(accountEdit);

    layout->addWidget(pinLabel);
    layout->addWidget(pinEdit);

    layout->addSpacing(20);
    layout->addWidget(loginButton);
    layout->addWidget(messageLabel);

    connect(loginButton, &QPushButton::clicked,
            this, &MainWindow::login);
}

void MainWindow::login()
{
    int enteredAccount = accountEdit->text().toInt();
    int enteredPin = pinEdit->text().toInt();

    if (enteredAccount == accountNo && enteredPin == pin)
    {
        showMenu();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Login Failed",
            "Invalid Account Number or PIN!"
            );
    }
}

void MainWindow::showMenu()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    central->setStyleSheet(
        "QWidget {"
        "background-color: #f2f5f9;"
        "}"

        "QLabel {"
        "color: #1f2937;"
        "}"

        "QPushButton {"
        "background-color: #2563eb;"
        "color: white;"
        "border: none;"
        "border-radius: 10px;"
        "padding: 15px;"
        "font-size: 17px;"
        "font-weight: bold;"
        "}"

        "QPushButton:hover {"
        "background-color: #1d4ed8;"
        "}"

        "QPushButton:pressed {"
        "background-color: #1e40af;"
        "}"
        );

    QVBoxLayout *layout = new QVBoxLayout(central);

    QLabel *title = new QLabel("ATM MENU");

    title->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #1d4ed8;"
        );

    title->setAlignment(Qt::AlignCenter);

    QLabel *welcome =
        new QLabel("Select an option");

    welcome->setStyleSheet(
        "font-size: 17px;"
        "color: #64748b;"
        );

    welcome->setAlignment(Qt::AlignCenter);

    QPushButton *balanceButton =
        new QPushButton("CHECK BALANCE");

    QPushButton *depositButton =
        new QPushButton("DEPOSIT MONEY");

    QPushButton *withdrawButton =
        new QPushButton("WITHDRAW MONEY");

    QPushButton *exitButton =
        new QPushButton("EXIT");

    exitButton->setStyleSheet(
        "background-color: #dc2626;"
        "color: white;"
        "border: none;"
        "border-radius: 10px;"
        "padding: 15px;"
        "font-size: 17px;"
        "font-weight: bold;"
        );

    layout->addSpacing(35);
    layout->addWidget(title);
    layout->addWidget(welcome);

    layout->addSpacing(25);

    layout->addWidget(balanceButton);
    layout->addWidget(depositButton);
    layout->addWidget(withdrawButton);
    layout->addWidget(exitButton);

    layout->addSpacing(30);

    connect(balanceButton, &QPushButton::clicked,
            this, &MainWindow::checkBalance);

    connect(depositButton, &QPushButton::clicked,
            this, &MainWindow::deposit);

    connect(withdrawButton, &QPushButton::clicked,
            this, &MainWindow::withdraw);

    connect(exitButton, &QPushButton::clicked,
            this, &MainWindow::exitATM);
}

void MainWindow::checkBalance()
{
    QMessageBox::information(
        this,
        "Account Balance",
        "Your Current Balance\n\n"
        "Rs. " + QString::number(balance)
        );
}

void MainWindow::deposit()
{
    bool ok;

    int amount = QInputDialog::getInt(
        this,
        "Deposit Money",
        "Enter amount:",
        0,
        1,
        100000,
        1,
        &ok
        );

    if (ok)
    {
        balance = balance + amount;

        QMessageBox::information(
            this,
            "Deposit Successful",
            "Amount Deposited Successfully!\n\n"
            "New Balance = Rs. " +
                QString::number(balance)
            );
    }
}

void MainWindow::withdraw()
{
    bool ok;

    int amount = QInputDialog::getInt(
        this,
        "Withdraw Money",
        "Enter amount:",
        0,
        1,
        100000,
        1,
        &ok
        );

    if (ok)
    {
        if (amount <= balance)
        {
            balance = balance - amount;

            QMessageBox::information(
                this,
                "Withdrawal Successful",
                "Amount Withdrawn Successfully!\n\n"
                "New Balance = Rs. " +
                    QString::number(balance)
                );
        }
        else
        {
            QMessageBox::warning(
                this,
                "Insufficient Balance",
                "Insufficient Balance!"
                );
        }
    }
}

void MainWindow::exitATM()
{
    QMessageBox::information(
        this,
        "Thank You",
        "Thank you for using ATM System!"
        );

    close();
}