#ifndef PERFORMANCEPAGE_H
#define PERFORMANCEPAGE_H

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
#include <QLineEdit>
#include <QTextEdit>

class PerformancePage : public QWidget
{
    Q_OBJECT
public:
    explicit PerformancePage(QWidget *parent = nullptr);

private:
    void setupUi();
    void setupReviewsTab(QWidget *tab);
    void setupGoalsTab(QWidget *tab);
    QWidget *buildStatCard(const QString &title, const QString &value,
                           const QString &sub, const QString &icon,
                           const QString &color);
    QString makeStars(double rating);

    QTableWidget *m_reviewsTable;
};

#endif // PERFORMANCEPAGE_H
