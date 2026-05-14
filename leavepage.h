#ifndef LEAVEPAGE_H
#define LEAVEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QDialog>
#include <QComboBox>
#include <QDateEdit>
#include <QTextEdit>
#include <QLineEdit>

class ApplyLeaveDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ApplyLeaveDialog(QWidget *parent = nullptr);
    struct LeaveData {
        QString leaveType, startDate, endDate, reason;
        int days;
    };
    LeaveData data() const;
private:
    QComboBox *m_typeCombo;
    QDateEdit *m_startDate, *m_endDate;
    QTextEdit *m_reasonEdit;
};

class LeavePage : public QWidget
{
    Q_OBJECT
public:
    explicit LeavePage(QWidget *parent = nullptr);

private slots:
    void onApplyLeave();
    void onApprove(int row);
    void onReject(int row);

private:
    void setupUi();
    void setupRequestsTab(QWidget *tab);
    void setupBalanceTab(QWidget *tab);
    QWidget *buildStatCard(const QString &title, const QString &value,
                           const QString &sub, const QString &color);

    QTableWidget *m_requestsTable;

    struct LeaveRequest {
        QString id, employee, dept, leaveType, startDate, endDate;
        int days;
        QString status;
    };
    QVector<LeaveRequest> m_requests;
    void populateTable();
};

#endif // LEAVEPAGE_H
