#ifndef BENEFITSPAGE_H
#define BENEFITSPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QTabWidget>

class BenefitsPage : public QWidget
{
    Q_OBJECT
public:
    explicit BenefitsPage(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *buildBenefitCard(const QString &icon, const QString &iconBg,
                              const QString &title, const QString &desc,
                              const QString &amount, const QString &pct);
    QWidget *buildSummaryBar();
};

#endif // BENEFITSPAGE_H
