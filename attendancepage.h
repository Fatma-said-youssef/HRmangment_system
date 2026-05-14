#ifndef ATTENDANCEPAGE_H
#define ATTENDANCEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QTime>
#include <QTabWidget>
#include <QComboBox>
#include <QLineEdit>

class AttendancePage : public QWidget
{
    Q_OBJECT
public:
    explicit AttendancePage(QWidget *parent = nullptr);

private slots:
    void onCheckIn();
    void onCheckOut();
    void updateClock();
    void onTabChanged(int index);

private:
    void setupUi();
    void setupTodayTab(QWidget *tab);
    void setupShiftTab(QWidget *tab);
    QWidget *buildStatCard(const QString &title, const QString &value,
                           const QString &icon, const QString &color);

    // Status banner
    QFrame      *m_statusBanner;
    QLabel      *m_statusTitle;
    QLabel      *m_statusDetail;
    QLabel      *m_clockLabel;
    QPushButton *m_checkInBtn;
    QPushButton *m_checkOutBtn;

    QTableWidget *m_attendanceTable;
    QTimer       *m_timer;
    bool          m_checkedIn = false;
    QTime         m_checkInTime;

    QTabWidget   *m_tabWidget;
};

#endif // ATTENDANCEPAGE_H
