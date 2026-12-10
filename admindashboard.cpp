#include "admindashboard.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

AdminDashboard::AdminDashboard(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Workspace - Admin Dashboard");
    setMinimumSize(800, 600);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *welcomeLabel = new QLabel("Welcome to Admin Dashboard!");
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #2C3E50;"
    );

    QLabel *descriptionLabel =
        new QLabel("Manage users, employees and workspace operations.");
    descriptionLabel->setAlignment(Qt::AlignCenter);

    QPushButton *manageUsersButton =
        new QPushButton("Manage Users");

    QPushButton *manageEmployeesButton =
        new QPushButton("Manage Employees");

    QPushButton *logoutButton =
        new QPushButton("Logout");

    QString buttonStyle =
        "QPushButton {"
        "background-color: #3498DB;"
        "color: white;"
        "padding: 12px;"
        "font-size: 15px;"
        "border-radius: 6px;"
        "}"
        "QPushButton:hover {"
        "background-color: #2980B9;"
        "}";

    manageUsersButton->setStyleSheet(buttonStyle);
    manageEmployeesButton->setStyleSheet(buttonStyle);
    logoutButton->setStyleSheet(buttonStyle);

    mainLayout->addStretch();
    mainLayout->addWidget(welcomeLabel);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(manageUsersButton);
    mainLayout->addWidget(manageEmployeesButton);
    mainLayout->addWidget(logoutButton);
    mainLayout->addStretch();

    connect(manageUsersButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr, "Manage Users",
            "Manage Users page will be added soon."
        );
    });

    connect(manageEmployeesButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr, "Manage Employees",
            "Manage Employees page will be added soon."
        );
    });

    connect(logoutButton, &QPushButton::clicked,
            this, [this]() {
        close();
    });
}