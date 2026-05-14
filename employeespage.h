#ifndef EMPLOYEESPAGE_H
#define EMPLOYEESPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QDialog>
#include <QScrollArea>

class AddEmployeeDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddEmployeeDialog(QWidget *parent = nullptr);
    struct EmployeeData {
        QString name, department, position, location, email, phone, status;
    };
    EmployeeData data() const;

private:
    QLineEdit *m_nameEdit, *m_emailEdit, *m_phoneEdit,
              *m_positionEdit, *m_locationEdit;
    QComboBox *m_deptCombo, *m_statusCombo;
};

class EmployeesPage : public QWidget
{
    Q_OBJECT
public:
    explicit EmployeesPage(QWidget *parent = nullptr);

private slots:
    void onSearch(const QString &text);
    void onFilterDept(const QString &dept);
    void onAddEmployee();
    void onViewDetails(int row);

private:
    void setupUi();
    void populateTable();
    void applyFilter(const QString &search, const QString &dept);

    QLineEdit    *m_searchEdit;
    QComboBox    *m_deptFilter;
    QTableWidget *m_table;
    QPushButton  *m_addBtn;
    QLabel       *m_countLabel;

    struct Employee {
        QString initials, name, empId, department,
                position, location, status;
        QString avatarColor;
    };
    QVector<Employee> m_employees;
};

#endif // EMPLOYEESPAGE_H
