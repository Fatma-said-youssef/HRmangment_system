#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QScrollArea>

class StatCard : public QFrame
{
    Q_OBJECT
public:
    StatCard(const QString &title, const QString &value,
             const QString &icon,  const QString &change,
             bool positive, QWidget *parent = nullptr);
};

class DashboardPage : public QWidget
{
    Q_OBJECT
public:
    explicit DashboardPage(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *buildQuickActions();
    QWidget *buildRecentActivity();
    QWidget *buildAttendanceChart();
};

#endif // DASHBOARDPAGE_H
