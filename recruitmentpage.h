#ifndef RECRUITMENTPAGE_H
#define RECRUITMENTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>

class RecruitmentPage : public QWidget
{
    Q_OBJECT
public:
    explicit RecruitmentPage(QWidget *parent = nullptr);

private slots:
    void onCreateJobPosting();
    void onViewPipeline(const QString &job);

private:
    void setupUi();
    QWidget *buildJobCard(const QString &title, const QString &dept,
                          int openings, int applicants);
    QWidget *buildPipelineSection(const QString &jobTitle);
    QWidget *buildCandidateCard(const QString &initials, const QString &name,
                                int exp, int score, const QString &location,
                                const QStringList &skills, const QString &color);

    QWidget *m_pipelineContainer;
    QLabel  *m_pipelineTitle;
};

#endif // RECRUITMENTPAGE_H
