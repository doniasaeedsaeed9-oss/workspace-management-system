#include "employeedashboard.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

EmployeeDashboard::EmployeeDashboard(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Workspace - Employee Dashboard");
    setMinimumSize(800, 600);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *welcomeLabel = new QLabel("Welcome to Employee Dashboard!");
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #2C3E50;"
    );

    QLabel *descriptionLabel =
        new QLabel("Manage workspace bookings and spaces.");
    descriptionLabel->setAlignment(Qt::AlignCenter);

    QPushButton *viewBookingsButton =
        new QPushButton("View Bookings");

    QPushButton *manageSpacesButton =
        new QPushButton("Manage Spaces");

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

    viewBookingsButton->setStyleSheet(buttonStyle);
    manageSpacesButton->setStyleSheet(buttonStyle);
    logoutButton->setStyleSheet(buttonStyle);

    mainLayout->addStretch();
    mainLayout->addWidget(welcomeLabel);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(viewBookingsButton);
    mainLayout->addWidget(manageSpacesButton);
    mainLayout->addWidget(logoutButton);
    mainLayout->addStretch();

    connect(viewBookingsButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr, "Bookings",
            "View Bookings page will be added soon."
        );
    });

    connect(manageSpacesButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr, "Manage Spaces",
            "Manage Spaces page will be added soon."
        );
    });

    connect(logoutButton, &QPushButton::clicked,
            this, [this]() {
        close();
    });
}