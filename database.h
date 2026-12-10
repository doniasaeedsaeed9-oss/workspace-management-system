#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariantMap>
#include <QList>

class DatabaseManager {
public:
    static DatabaseManager& instance();

    bool connectAndInit(const QString& dbName = "workspace.db");
    QSqlDatabase database() const;
    bool isOpen() const;

    // USERS CRUD
    bool addUser(const QString& fullName,
                 const QString& username,
                 const QString& password,
                 const QString& role);
    QSqlQuery getUsers();
    bool updateUser(int userId,
                    const QString& fullName,
                    const QString& username,
                    const QString& role);
    bool deleteUser(int userId);

    // USER AUTHENTICATION
    bool registerUser(const QString& fullName,
                      const QString& username,
                      const QString& password);

    bool loginUser(const QString& username,
                   const QString& password,
                   int& userId,
                   QString& role);

    // SPACES CRUD
    bool addSpace(const QString& spaceName,
                  const QString& spaceType,
                  double hourlyRate,
                  const QString& status);
    QSqlQuery getSpaces();
    bool updateSpace(int spaceId,
                     const QString& spaceName,
                     const QString& spaceType,
                     double hourlyRate,
                     const QString& status);
    bool deleteSpace(int spaceId);

    // BOOKINGS CRUD
    bool addBooking(int userId,
                    int spaceId,
                    const QString& startTime,
                    int duration,
                    const QString& endTime,
                    double hourlyRate,
                    double totalPrice,
                    const QString& paymentStatus);
    QSqlQuery getBookings();
    bool updateBooking(int bookingId,
                       const QString& startTime,
                       int duration,
                       const QString& endTime,
                       double hourlyRate,
                       double totalPrice,
                       const QString& paymentStatus);
    bool deleteBooking(int bookingId);

    // EXTRA QUERIES
    QVariantMap getUserByUsername(const QString& username);
    QVariantMap getUserById(int userId);
    QVariantMap getSpaceById(int spaceId);
    QList<QVariantMap> getAvailableSpaces();
    QList<QVariantMap> getBookingsByUser(int userId);
    QList<QVariantMap> getAllBookingsWithDetails();
    QVariantMap getBookingDetails(int bookingId);

private:
    DatabaseManager() = default;
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool createTables();

    QSqlDatabase m_db;
};

#endif // DATABASE_H