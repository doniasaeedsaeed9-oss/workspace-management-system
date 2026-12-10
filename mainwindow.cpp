#include "userdashboard.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "database.h"
#include "employeedashboard.h"
#include "admindashboard.h"

#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QPushButton *registerButton =
        new QPushButton("CREATE ACCOUNT", ui->loginCard);

    registerButton->setGeometry(45, 440, 350, 48);

    registerButton->setCursor(Qt::PointingHandCursor);

    registerButton->setStyleSheet(
        "QPushButton {"
        "background-color: #248C91;"
        "color: white;"
        "border: none;"
        "border-radius: 9px;"
        "font-size: 15px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #1B7075;"
        "}"
    );
    // Login Button
    connect(ui->pushButton, &QPushButton::clicked,
            this, [this]() {

        QString username = ui->lineEdit->text().trimmed();
        QString password = ui->lineEdit_2->text();

        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "Login",
                                 "Please enter username and password.");
            return;
        }

        currentUserId = -1;
        currentUserRole.clear();

        bool success = DatabaseManager::instance().loginUser(
            username, password, currentUserId, currentUserRole
        );

        if (!success) {
            QMessageBox::warning(this, "Login Failed",
                                 "Invalid username or password.");
            return;
        }

        if (currentUserRole == "User") {
            UserDashboard *dashboard = new UserDashboard();

            dashboard->setAttribute(Qt::WA_DeleteOnClose);

            connect(dashboard, &QObject::destroyed,
                    this, [this]() {
                this->show();
            });

            this->hide();
            dashboard->show();
        }
        else if (currentUserRole == "Employee") {
            EmployeeDashboard *dashboard = new EmployeeDashboard();

            dashboard->setAttribute(Qt::WA_DeleteOnClose);

            connect(dashboard, &QObject::destroyed,
                    this, [this]() {
                this->show();
            });

            this->hide();
            dashboard->show();
        }
        else if (currentUserRole == "Admin") {
            AdminDashboard *dashboard = new AdminDashboard();

            dashboard->setAttribute(Qt::WA_DeleteOnClose);

            connect(dashboard, &QObject::destroyed,
                    this, [this]() {
                this->show();
            });

            this->hide();
            dashboard->show();
        }
        else {
            QMessageBox::warning(this, "Login",
                                 "Unknown account role.");
        }
    });

    // Register Button
    connect(registerButton, &QPushButton::clicked,
            this, [this]() {

        bool ok = false;

        QString fullName = QInputDialog::getText(
            this, "Create Account",
            "Enter your full name:",
            QLineEdit::Normal, "", &ok
        ).trimmed();

        if (!ok) return;

        if (fullName.isEmpty()) {
            QMessageBox::warning(this, "Register",
                                 "Full name cannot be empty.");
            return;
        }

        QString username = QInputDialog::getText(
            this, "Create Account",
            "Choose a username:",
            QLineEdit::Normal, "", &ok
        ).trimmed();

        if (!ok) return;

        if (username.isEmpty()) {
            QMessageBox::warning(this, "Register",
                                 "Username cannot be empty.");
            return;
        }

        QString password = QInputDialog::getText(
            this, "Create Account",
            "Choose a password:",
            QLineEdit::Password, "", &ok
        );

        if (!ok) return;

        if (password.isEmpty()) {
            QMessageBox::warning(this, "Register",
                                 "Password cannot be empty.");
            return;
        }

        QString confirmPassword = QInputDialog::getText(
            this, "Create Account",
            "Confirm your password:",
            QLineEdit::Password, "", &ok
        );

        if (!ok) return;

        if (password != confirmPassword) {
            QMessageBox::warning(this, "Register",
                                 "Passwords do not match.");
            return;
        }

        bool registered =
            DatabaseManager::instance().registerUser(
                fullName, username, password
            );

        if (registered) {
            QMessageBox::information(
                this, "Register Successful",
                "Your account has been created successfully. You can now login."
            );
        }
        else {
            QMessageBox::warning(
                this, "Register Failed",
                "Could not create account. The username may already exist."
            );
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}