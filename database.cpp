#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QCryptographicHash>

namespace {
QVariantMap recordToMap(const QSqlQuery& query) {
    QVariantMap row;
    QSqlRecord rec = query.record();
    for (int i = 0; i < rec.count(); ++i) {
        row.insert(rec.fieldName(i), query.value(i));
    }
    return row;
}
} // namespace

// Singleton
DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

// Destructor
DatabaseManager::~DatabaseManager() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

// Database Connection
bool DatabaseManager::connectAndInit(const QString& dbName) {
    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        m_db = QSqlDatabase::database("qt_sql_default_connection");
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE");
    }

    m_db.setDatabaseName(dbName);

    if (!m_db.open()) {
        qCritical() << "[DB Error]" << m_db.lastError().text();
        return false;
    }

    QSqlQuery query(m_db);
    if (!query.exec("PRAGMA foreign_keys = ON;")) {
        qCritical() << "[Foreign Keys Error]" << query.lastError().text();
        return false;
    }

    if (!createTables()) {
        return false;
    }

    qDebug() << "[DB Success] Connected:" << dbName;
    return true;
}

// Return Database
QSqlDatabase DatabaseManager::database() const {
    return m_db;
}

// Check Connection
bool DatabaseManager::isOpen() const {
    return m_db.isOpen();
}

// Create Tables
bool DatabaseManager::createTables() {
    QSqlQuery query(m_db);

    QString users = R"(
        CREATE TABLE IF NOT EXISTS Users (
            user_id INTEGER PRIMARY KEY AUTOINCREMENT,
            full_name TEXT NOT NULL,
            username TEXT NOT NULL UNIQUE,
            password_hash TEXT NOT NULL,
            role TEXT NOT NULL
            CHECK(role IN ('User', 'Employee', 'Admin'))
        )
    )";

    QString spaces = R"(
        CREATE TABLE IF NOT EXISTS Spaces (
            space_id INTEGER PRIMARY KEY AUTOINCREMENT,
            space_name TEXT NOT NULL,
            space_type TEXT NOT NULL,
            hourly_rate REAL NOT NULL CHECK(hourly_rate >= 0),
            status TEXT NOT NULL
            CHECK(status IN ('Available', 'Unavailable'))
        )
    )";

    QString bookings = R"(
        CREATE TABLE IF NOT EXISTS Bookings (
            booking_id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            space_id INTEGER NOT NULL,
            start_time TEXT NOT NULL,
            duration INTEGER NOT NULL CHECK(duration > 0),
            end_time TEXT NOT NULL,
            hourly_rate_at_booking REAL NOT NULL CHECK(hourly_rate_at_booking >= 0),
            total_price REAL NOT NULL CHECK(total_price >= 0),
            payment_status TEXT NOT NULL
            CHECK(payment_status IN ('Paid', 'Unpaid')),
            FOREIGN KEY(user_id) REFERENCES Users(user_id),
            FOREIGN KEY(space_id) REFERENCES Spaces(space_id)
        )
    )";

    if (!query.exec(users)) {
        qCritical() << "[Users Table Error]" << query.lastError().text();
        return false;
    }

    if (!query.exec(spaces)) {
        qCritical() << "[Spaces Table Error]" << query.lastError().text();
        return false;
    }

    if (!query.exec(bookings)) {
        qCritical() << "[Bookings Table Error]" << query.lastError().text();
        return false;
    }

    return true;
}

// ==================== USERS CRUD ====================
// CREATE USER
bool DatabaseManager::addUser(const QString& fullName,
                              const QString& username,
                              const QString& password,
                              const QString& role) {
    QString hashedPassword =
        QCryptographicHash::hash(
            password.toUtf8(),
            QCryptographicHash::Sha256
        ).toHex();

    QSqlQuery query(m_db);

    query.prepare(
        "INSERT INTO Users "
        "(full_name, username, password_hash, role) "
        "VALUES (:name, :username, :password, :role)"
    );

    query.bindValue(":name", fullName);
    query.bindValue(":username", username);
    query.bindValue(":password", hashedPassword);
    query.bindValue(":role", role);

    if (!query.exec()) {
        qCritical() << "[Add User Error]"
                    << query.lastError().text();
        return false;
    }

    return true;
}

// READ USERS
QSqlQuery DatabaseManager::getUsers() {
    QSqlQuery query(m_db);
    query.exec(
        "SELECT user_id, full_name, username, role FROM Users"
        );
    return query;
}

// UPDATE USER
bool DatabaseManager::updateUser(int userId,
                                 const QString& fullName,
                                 const QString& username,
                                 const QString& role) {
    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE Users SET "
        "full_name = :name, "
        "username = :username, "
        "role = :role "
        "WHERE user_id = :id"
        );
    query.bindValue(":name", fullName);
    query.bindValue(":username", username);
    query.bindValue(":role", role);
    query.bindValue(":id", userId);

    if (!query.exec()) {
        qCritical() << "[Update User Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// DELETE USER
bool DatabaseManager::deleteUser(int userId) {
    QSqlQuery query(m_db);
    query.prepare(
        "DELETE FROM Users WHERE user_id = :id"
        );
    query.bindValue(":id", userId);

    if (!query.exec()) {
        qCritical() << "[Delete User Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
// ==================== USER AUTHENTICATION ====================

// REGISTER USER
bool DatabaseManager::registerUser(
    const QString& fullName,
    const QString& username,
    const QString& password)
{
    QString hashedPassword =
        QCryptographicHash::hash(
            password.toUtf8(),
            QCryptographicHash::Sha256
        ).toHex();

    QSqlQuery query(m_db);

    query.prepare(
        "INSERT INTO Users "
        "(full_name, username, password_hash, role) "
        "VALUES (:name, :username, :password, :role)"
    );

    query.bindValue(":name", fullName);
    query.bindValue(":username", username);
    query.bindValue(":password", hashedPassword);
    query.bindValue(":role", "User");

    if (!query.exec()) {
        qCritical() << "[Register Error]"
                    << query.lastError().text();
        return false;
    }

    return true;
}


// LOGIN USER
bool DatabaseManager::loginUser(
    const QString& username,
    const QString& password,
    int& userId,
    QString& role)
{
    QString hashedPassword =
        QCryptographicHash::hash(
            password.toUtf8(),
            QCryptographicHash::Sha256
        ).toHex();

    QSqlQuery query(m_db);

    query.prepare(
        "SELECT user_id, password_hash, role "
        "FROM Users WHERE username = :username"
    );

    query.bindValue(":username", username);

    if (!query.exec()) {
        qCritical() << "[Login Error]"
                    << query.lastError().text();
        return false;
    }

    if (query.next()) {
        QString savedPassword =
            query.value("password_hash").toString();

        if (savedPassword == hashedPassword) {
            userId = query.value("user_id").toInt();
            role = query.value("role").toString();

            return true;
        }
    }

    return false;
}

// ==================== SPACES CRUD ====================
// CREATE SPACE
bool DatabaseManager::addSpace(const QString& spaceName,
                               const QString& spaceType,
                               double hourlyRate,
                               const QString& status) {
    QSqlQuery query(m_db);
    query.prepare(
        "INSERT INTO Spaces "
        "(space_name, space_type, hourly_rate, status) "
        "VALUES (:name, :type, :rate, :status)"
        );
    query.bindValue(":name", spaceName);
    query.bindValue(":type", spaceType);
    query.bindValue(":rate", hourlyRate);
    query.bindValue(":status", status);

    if (!query.exec()) {
        qCritical() << "[Add Space Error]" << query.lastError().text();
        return false;
    }
    return true;
}

// READ SPACES
QSqlQuery DatabaseManager::getSpaces() {
    QSqlQuery query(m_db);
    query.exec(
        "SELECT space_id, space_name, space_type, "
        "hourly_rate, status FROM Spaces"
        );
    return query;
}

// UPDATE SPACE
bool DatabaseManager::updateSpace(int spaceId,
                                  const QString& spaceName,
                                  const QString& spaceType,
                                  double hourlyRate,
                                  const QString& status) {
    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE Spaces SET "
        "space_name = :name, "
        "space_type = :type, "
        "hourly_rate = :rate, "
        "status = :status "
        "WHERE space_id = :id"
        );
    query.bindValue(":name", spaceName);
    query.bindValue(":type", spaceType);
    query.bindValue(":rate", hourlyRate);
    query.bindValue(":status", status);
    query.bindValue(":id", spaceId);

    if (!query.exec()) {
        qCritical() << "[Update Space Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// DELETE SPACE
bool DatabaseManager::deleteSpace(int spaceId) {
    QSqlQuery query(m_db);
    query.prepare(
        "DELETE FROM Spaces WHERE space_id = :id"
        );
    query.bindValue(":id", spaceId);

    if (!query.exec()) {
        qCritical() << "[Delete Space Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// ==================== BOOKINGS CRUD ====================
// CREATE BOOKING
bool DatabaseManager::addBooking(int userId,
                                 int spaceId,
                                 const QString& startTime,
                                 int duration,
                                 const QString& endTime,
                                 double hourlyRate,
                                 double totalPrice,
                                 const QString& paymentStatus) {
    QSqlQuery query(m_db);
    query.prepare(
        "INSERT INTO Bookings "
        "(user_id, space_id, start_time, duration, end_time, "
        "hourly_rate_at_booking, total_price, payment_status) "
        "VALUES (:userId, :spaceId, :start, :duration, :end, "
        ":rate, :total, :payment)"
        );
    query.bindValue(":userId", userId);
    query.bindValue(":spaceId", spaceId);
    query.bindValue(":start", startTime);
    query.bindValue(":duration", duration);
    query.bindValue(":end", endTime);
    query.bindValue(":rate", hourlyRate);
    query.bindValue(":total", totalPrice);
    query.bindValue(":payment", paymentStatus);

    if (!query.exec()) {
        qCritical() << "[Add Booking Error]" << query.lastError().text();
        return false;
    }
    return true;
}

// READ BOOKINGS
QSqlQuery DatabaseManager::getBookings() {
    QSqlQuery query(m_db);
    query.exec(
        "SELECT booking_id, user_id, space_id, start_time, "
        "duration, end_time, hourly_rate_at_booking, "
        "total_price, payment_status FROM Bookings"
        );
    return query;
}

// UPDATE BOOKING
bool DatabaseManager::updateBooking(int bookingId,
                                    const QString& startTime,
                                    int duration,
                                    const QString& endTime,
                                    double hourlyRate,
                                    double totalPrice,
                                    const QString& paymentStatus) {
    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE Bookings SET "
        "start_time = :start, "
        "duration = :duration, "
        "end_time = :end, "
        "hourly_rate_at_booking = :rate, "
        "total_price = :total, "
        "payment_status = :payment "
        "WHERE booking_id = :id"
        );
    query.bindValue(":start", startTime);
    query.bindValue(":duration", duration);
    query.bindValue(":end", endTime);
    query.bindValue(":rate", hourlyRate);
    query.bindValue(":total", totalPrice);
    query.bindValue(":payment", paymentStatus);
    query.bindValue(":id", bookingId);

    if (!query.exec()) {
        qCritical() << "[Update Booking Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// DELETE BOOKING
bool DatabaseManager::deleteBooking(int bookingId) {
    QSqlQuery query(m_db);
    query.prepare(
        "DELETE FROM Bookings WHERE booking_id = :id"
        );
    query.bindValue(":id", bookingId);

    if (!query.exec()) {
        qCritical() << "[Delete Booking Error]" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// ==================== EXTRA QUERIES ====================
// 1. البحث عن مستخدم بالـ Username
QVariantMap DatabaseManager::getUserByUsername(const QString& username) {
    QSqlQuery query(m_db);
    query.prepare(
        "SELECT user_id, full_name, username, role "
        "FROM Users WHERE username = :username LIMIT 1"
        );
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        return recordToMap(query);
    }
    if (query.lastError().isValid()) {
        qCritical() << "[Get User By Username Error]" << query.lastError().text();
    }
    return {};
}

// 2. جلب مستخدم بالـ ID
QVariantMap DatabaseManager::getUserById(int userId) {
    QSqlQuery query(m_db);
    query.prepare(
        "SELECT user_id, full_name, username, role "
        "FROM Users WHERE user_id = :id LIMIT 1"
        );
    query.bindValue(":id", userId);

    if (query.exec() && query.next()) {
        return recordToMap(query);
    }
    if (query.lastError().isValid()) {
        qCritical() << "[Get User By ID Error]" << query.lastError().text();
    }
    return {};
}

// 3. جلب مساحة بالـ ID
QVariantMap DatabaseManager::getSpaceById(int spaceId) {
    QSqlQuery query(m_db);
    query.prepare(
        "SELECT space_id, space_name, space_type, hourly_rate, status "
        "FROM Spaces WHERE space_id = :id LIMIT 1"
        );
    query.bindValue(":id", spaceId);

    if (query.exec() && query.next()) {
        return recordToMap(query);
    }
    if (query.lastError().isValid()) {
        qCritical() << "[Get Space By ID Error]" << query.lastError().text();
    }
    return {};
}

// 4. عرض المساحات المتاحة
QList<QVariantMap> DatabaseManager::getAvailableSpaces() {
    QList<QVariantMap> result;
    QSqlQuery query(m_db);
    if (query.exec(
            "SELECT space_id, space_name, space_type, hourly_rate, status "
            "FROM Spaces WHERE status = 'Available' ORDER BY space_id ASC"
            )) {
        while (query.next()) {
            result.append(recordToMap(query));
        }
    } else {
        qCritical() << "[Get Available Spaces Error]" << query.lastError().text();
    }
    return result;
}

// 5. عرض حجوزات مستخدم معين
QList<QVariantMap> DatabaseManager::getBookingsByUser(int userId) {
    QList<QVariantMap> result;
    QSqlQuery query(m_db);
    query.prepare(
        "SELECT booking_id, user_id, space_id, start_time, duration, "
        "end_time, hourly_rate_at_booking, total_price, payment_status "
        "FROM Bookings WHERE user_id = :userId ORDER BY booking_id DESC"
        );
    query.bindValue(":userId", userId);

    if (query.exec()) {
        while (query.next()) {
            result.append(recordToMap(query));
        }
    } else {
        qCritical() << "[Get Bookings By User Error]" << query.lastError().text();
    }
    return result;
}

// 6. عرض كل الحجوزات مع بيانات المستخدم والمساحة باستخدام JOIN
QList<QVariantMap> DatabaseManager::getAllBookingsWithDetails() {
    QList<QVariantMap> result;
    QSqlQuery query(m_db);
    QString sql = R"(
        SELECT
            b.booking_id,
            b.user_id,
            u.full_name,
            u.username,
            b.space_id,
            s.space_name,
            s.space_type,
            b.start_time,
            b.duration,
            b.end_time,
            b.hourly_rate_at_booking,
            b.total_price,
            b.payment_status
        FROM Bookings b
        INNER JOIN Users u ON b.user_id = u.user_id
        INNER JOIN Spaces s ON b.space_id = s.space_id
        ORDER BY b.booking_id DESC
    )";

    if (query.exec(sql)) {
        while (query.next()) {
            result.append(recordToMap(query));
        }
    } else {
        qCritical() << "[Get All Bookings With Details Error]" << query.lastError().text();
    }
    return result;
}

// 7. جلب تفاصيل حجز معين
QVariantMap DatabaseManager::getBookingDetails(int bookingId) {
    QSqlQuery query(m_db);
    QString sql = R"(
        SELECT
            b.booking_id,
            b.user_id,
            u.full_name,
            u.username,
            b.space_id,
            s.space_name,
            s.space_type,
            b.start_time,
            b.duration,
            b.end_time,
            b.hourly_rate_at_booking,
            b.total_price,
            b.payment_status
        FROM Bookings b
        INNER JOIN Users u ON b.user_id = u.user_id
        INNER JOIN Spaces s ON b.space_id = s.space_id
        WHERE b.booking_id = :bookingId
        LIMIT 1
    )";
    query.prepare(sql);
    query.bindValue(":bookingId", bookingId);

    if (query.exec() && query.next()) {
        return recordToMap(query);
    }
    if (query.lastError().isValid()) {
        qCritical() << "[Get Booking Details Error]" << query.lastError().text();
    }
    return {};
}