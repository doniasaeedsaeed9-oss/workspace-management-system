#include "mainwindow.h"
#include "database.h"
#include <QApplication>
#include <QCoreApplication>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFileInfo>


int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    QString dbPath = QCoreApplication::applicationDirPath() + "/workspace.db";
    qDebug() << "App dir:" << QCoreApplication::applicationDirPath();
    qDebug() << "Target DB path:" << dbPath;
    qDebug() << "Exists:" << QFileInfo::exists(dbPath);

    if (!DatabaseManager::instance().connectAndInit(dbPath)) {
        QMessageBox::critical(nullptr, "Database Error", QString::fromUtf8("فشل الاتصال بقاعدة البيانات!"));
        return -1;
    }


    // bool deleted = DatabaseManager::instance().deleteUser(3);

    // qDebug() << "Delete User Result:" << deleted;




    // QSqlQuery users = DatabaseManager::instance().getUsers();

    // while (users.next()) {
    //     qDebug() << "User ID:" << users.value(0).toInt()
    //     << "Name:" << users.value(1).toString()
    //     << "Username:" << users.value(2).toString()
    //     << "Role:" << users.value(3).toString();
    // }




    // ===== TEST SPACES CRUD =====

    // bool spaceAdded = DatabaseManager::instance().addSpace(
    //     "CRUD Test Space",
    //     "Meeting Room",
    //     150,
    //     "Available"
    //     );

    // qDebug() << "SPACE CREATE:" << spaceAdded;

    // // Find test space ID
    // QSqlQuery spaceQuery(DatabaseManager::instance().database());
    // spaceQuery.prepare(
    //     "SELECT space_id FROM Spaces WHERE space_name = :name"
    //     );
    // spaceQuery.bindValue(":name", "CRUD Test Space");

    // int spaceId = -1;

    // if (spaceQuery.exec() && spaceQuery.next()) {
    //     spaceId = spaceQuery.value(0).toInt();
    // }

    // // UPDATE
    // if (spaceId != -1) {
    //     qDebug() << "SPACE UPDATE:"
    //              << DatabaseManager::instance().updateSpace(
    //                     spaceId,
    //                     "Updated Test Space",
    //                     "Meeting Room",
    //                     200,
    //                     "Available"
    //                     );
    // }

    // // READ
    // QSqlQuery spaces = DatabaseManager::instance().getSpaces();

    // while (spaces.next()) {
    //     qDebug() << "SPACE:"
    //              << spaces.value(0).toInt()
    //              << spaces.value(1).toString();
    // }

    // // DELETE
    // if (spaceId != -1) {
    //     qDebug() << "SPACE DELETE:"
    //              << DatabaseManager::instance().deleteSpace(spaceId);
    // }


    // ===== TEST BOOKINGS CRUD =====

    QSqlQuery userQuery(DatabaseManager::instance().database());
    userQuery.exec("SELECT user_id FROM Users LIMIT 1");

    int userId = -1;
    if (userQuery.next())
        userId = userQuery.value(0).toInt();

    QSqlQuery spaceQuery(DatabaseManager::instance().database());
    bool spaceAdded = DatabaseManager::instance().addSpace(
        "Booking Test Room",
        "Meeting Room",
        200,
        "Available"
        );

    qDebug() << "TEST SPACE CREATED:" << spaceAdded;

    spaceQuery.exec(
        "SELECT space_id FROM Spaces WHERE space_name = 'Booking Test Room' ORDER BY space_id DESC LIMIT 1"
        );

    int spaceId = -1;
    if (spaceQuery.next())
        spaceId = spaceQuery.value(0).toInt();

    qDebug() << "USER ID:" << userId;
    qDebug() << "SPACE ID:" << spaceId;

    if (userId != -1 && spaceId != -1) {

        bool added = DatabaseManager::instance().addBooking(
            userId,
            spaceId,
            "2026-12-10 10:00",
            1,
            "2026-12-10 11:00",
            200,
            200,
            "Unpaid"
            );

        qDebug() << "BOOKING CREATE:" << added;

        QSqlQuery idQuery(DatabaseManager::instance().database());
        idQuery.exec("SELECT MAX(booking_id) FROM Bookings");

        int bookingId = -1;
        if (idQuery.next())
            bookingId = idQuery.value(0).toInt();

        qDebug() << "BOOKING ID:" << bookingId;

        QSqlQuery bookings = DatabaseManager::instance().getBookings();

        while (bookings.next()) {
            qDebug() << "BOOKING:"
                     << bookings.value(0).toInt()
                     << bookings.value(1).toInt()
                     << bookings.value(2).toInt();
        }

        if (bookingId != -1) {
            qDebug() << "BOOKING UPDATE:"
                     << DatabaseManager::instance().updateBooking(
                            bookingId,
                            "2026-12-10 10:00",
                            1,
                            "2026-12-10 11:00",
                            200,
                            200,
                            "Paid"
                            );

            qDebug() << "BOOKING DELETE:"
                     << DatabaseManager::instance().deleteBooking(bookingId);
        }

    } else {
        qDebug() << "Cannot test: User or Space not found!";
    }


    MainWindow w;
    w.show();
    return a.exec();
}