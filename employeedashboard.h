#ifndef EMPLOYEEDASHBOARD_H
#define EMPLOYEEDASHBOARD_H

#include <QWidget>
#include <QString>

class EmployeeDashboard : public QWidget
{
    Q_OBJECT
private:
    int employeeId;
    QString username;
public:
    explicit EmployeeDashboard(QWidget *parent = nullptr);

signals:

};

#endif // EMPLOYEEDASHBOARD_H
