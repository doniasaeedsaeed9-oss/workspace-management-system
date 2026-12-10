#include "userdashboard.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

UserDashboard::UserDashboard(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Workspace - User Dashboard");
    setMinimumSize(800, 600);

    // Main Layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Welcome Message
    QLabel *welcomeLabel = new QLabel("Welcome to Workspace!");
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #2C3E50;"
    );

    // Description
    QLabel *descriptionLabel =
        new QLabel("Manage your workspace bookings easily.");
    descriptionLabel->setAlignment(Qt::AlignCenter);

    // Buttons
    QPushButton *viewSpacesButton =
        new QPushButton("View Available Spaces");

    QPushButton *myBookingsButton =
        new QPushButton("My Bookings");

    QPushButton *logoutButton =
        new QPushButton("Logout");

    // Button Style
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

    viewSpacesButton->setStyleSheet(buttonStyle);
    myBookingsButton->setStyleSheet(buttonStyle);
    logoutButton->setStyleSheet(buttonStyle);

    // Add Widgets
    mainLayout->addStretch();
    mainLayout->addWidget(welcomeLabel);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(viewSpacesButton);
    mainLayout->addWidget(myBookingsButton);
    mainLayout->addWidget(logoutButton);
    mainLayout->addStretch();

    // View Spaces
    connect(viewSpacesButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr,
            "Available Spaces",
            "Available Spaces page will be added soon."
        );
    });

    // My Bookings
    connect(myBookingsButton, &QPushButton::clicked,
            this, []() {
        QMessageBox::information(
            nullptr,
            "My Bookings",
            "My Bookings page will be added soon."
        );
    });

    // Logout
    connect(logoutButton, &QPushButton::clicked,
            this, [this]() {
        close();
    });
}