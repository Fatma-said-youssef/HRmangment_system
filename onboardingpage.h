#ifndef ONBOARDINGPAGE_H
#define ONBOARDINGPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QCheckBox>
#include <QProgressBar>

class OnboardingPage : public QWidget
{
    Q_OBJECT
public:
    explicit OnboardingPage(QWidget *parent = nullptr);

private slots:
    void onTaskChecked(int taskId, bool checked);

private:
    void setupUi();
    QWidget *buildTaskSection(const QString &title, const QString &icon,
                              const QVector<QPair<int,QString>> &tasks,
                              const QVector<bool> &done);
    void updateProgress();

    QLabel       *m_progressLabel;
    QProgressBar *m_progressBar;
    int           m_totalTasks  = 0;
    int           m_doneTasks   = 0;
};

#endif // ONBOARDINGPAGE_H
