#ifndef USERDASHBOARD_H
#define USERDASHBOARD_H

#include <QWidget>
#include <QString>

class UserDashboard : public QWidget
{
    Q_OBJECT
private:
    int userId;
    QString username;
public:
    explicit UserDashboard(QWidget *parent = nullptr);

signals:

};

#endif // USERDASHBOARD_H
