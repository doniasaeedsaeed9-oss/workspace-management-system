#ifndef ADMINDASHBOARD_H
#define ADMINDASHBOARD_H

#include <QWidget>
#include <QString>

class AdminDashboard : public QWidget
{
    Q_OBJECT
private:
    int adminId;
    QString username;
public:
    explicit AdminDashboard(QWidget *parent = nullptr);

signals:

};

#endif // ADMINDASHBOARD_H
