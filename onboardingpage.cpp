#include "onboardingpage.h"

OnboardingPage::OnboardingPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void OnboardingPage::setupUi()
{
    setObjectName("onboardPage");
    setStyleSheet("QWidget#onboardPage{background:#F8FAFC;}");

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *container = new QWidget();
    scroll->setWidget(container);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->addWidget(scroll);

    auto *layout = new QVBoxLayout(container);
    layout->setContentsMargins(32,28,32,28);
    layout->setSpacing(20);

    // ── Header ──
    auto *titleCol = new QVBoxLayout();
    auto *pageTitle = new QLabel("Onboarding", container);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub = new QLabel("Complete your onboarding checklist to get started", container);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle); titleCol->addWidget(pageSub); titleCol->setSpacing(2);
    layout->addLayout(titleCol);

    // ── Progress card ──
    auto *progressCard = new QFrame(container);
    progressCard->setObjectName("progressCard");
    auto *pcLayout = new QVBoxLayout(progressCard);
    pcLayout->setContentsMargins(24,20,24,20);
    pcLayout->setSpacing(10);

    auto *pcHeader = new QHBoxLayout();
    auto *pcTitle = new QLabel("🚀  Welcome, John Doe!", progressCard);
    pcTitle->setStyleSheet("font-size:16px;font-weight:bold;color:#1E293B;");
    m_progressLabel = new QLabel("0 / 12 tasks completed", progressCard);
    m_progressLabel->setStyleSheet("font-size:12px;color:#64748B;");
    pcHeader->addWidget(pcTitle);
    pcHeader->addStretch();
    pcHeader->addWidget(m_progressLabel);
    pcLayout->addLayout(pcHeader);

    m_progressBar = new QProgressBar(progressCard);
    m_progressBar->setRange(0,100);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);
    m_progressBar->setFixedHeight(8);
    m_progressBar->setStyleSheet(R"(
        QProgressBar{background:#E8ECF2;border-radius:4px;border:none;}
        QProgressBar::chunk{background:#2563EB;border-radius:4px;}
    )");
    pcLayout->addWidget(m_progressBar);

    auto *pcSub = new QLabel("Complete all tasks to finish your onboarding process", progressCard);
    pcSub->setStyleSheet("font-size:11px;color:#94A3B8;");
    pcLayout->addWidget(pcSub);

    progressCard->setStyleSheet("QFrame#progressCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    layout->addWidget(progressCard);

    // ── Task sections ──
    auto *contentRow = new QHBoxLayout();
    contentRow->setSpacing(16);

    auto *leftCol  = new QVBoxLayout();
    auto *rightCol = new QVBoxLayout();
    leftCol->setSpacing(14);
    rightCol->setSpacing(14);

    leftCol->addWidget(buildTaskSection("📋  Account Setup", "Account",
        {{1,"Set up your work email account"},
         {2,"Enable two-factor authentication"},
         {3,"Complete your employee profile"},
         {4,"Upload your profile photo"}},
        {true, true, true, false}));

    leftCol->addWidget(buildTaskSection("📚  Training & Compliance", "Training",
        {{9, "Complete data security training"},
         {10,"Review code of conduct policy"},
         {11,"Complete workplace safety training"},
         {12,"Sign required compliance documents"}},
        {true, false, false, false}));

    rightCol->addWidget(buildTaskSection("🔧  Tools & Access", "Tools",
        {{5,"Access HR portal and review features"},
         {6,"Set up development environment"},
         {7,"Join team communication channels"},
         {8,"Request required software licenses"}},
        {true, true, false, false}));

    rightCol->addWidget(buildTaskSection("🤝  Team Integration", "Team",
        {{13,"Meet with your direct manager"},
         {14,"Attend team standup meeting"},
         {15,"Schedule 30-day check-in"},
         {16,"Complete buddy program orientation"}},
        {true, false, false, false}));

    contentRow->addLayout(leftCol, 1);
    contentRow->addLayout(rightCol, 1);
    layout->addLayout(contentRow);
    layout->addStretch();

    updateProgress();
}

QWidget *OnboardingPage::buildTaskSection(const QString &title, const QString &,
                                           const QVector<QPair<int,QString>> &tasks,
                                           const QVector<bool> &done)
{
    auto *card = new QFrame(this);
    card->setObjectName("taskCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18,16,18,16);
    layout->setSpacing(8);

    auto *titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;margin-bottom:4px;");
    layout->addWidget(titleLbl);

    for (int i = 0; i < tasks.size(); i++) {
        auto *row = new QHBoxLayout();
        row->setSpacing(10);

        auto *cb = new QCheckBox(card);
        cb->setChecked(done[i]);
        cb->setStyleSheet(R"(
            QCheckBox::indicator{width:18px;height:18px;border-radius:9px;
                                 border:2px solid #CBD5E0;}
            QCheckBox::indicator:checked{background:#2563EB;border:2px solid #2563EB;}
        )");

        if (done[i]) m_doneTasks++;
        m_totalTasks++;

        auto *taskLbl = new QLabel(tasks[i].second, card);
        taskLbl->setStyleSheet(done[i] ?
            "font-size:12px;color:#94A3B8;text-decoration:line-through;" :
            "font-size:12px;color:#334155;");

        int tid = tasks[i].first;
        connect(cb, &QCheckBox::toggled, this, [this, tid](bool ch){ onTaskChecked(tid, ch); });

        row->addWidget(cb);
        row->addWidget(taskLbl, 1);

        if (done[i]) {
            auto *checkIc = new QLabel("✅", card);
            checkIc->setStyleSheet("font-size:12px;");
            row->addWidget(checkIc);
        }

        layout->addLayout(row);
    }

    card->setStyleSheet("QFrame#taskCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}

void OnboardingPage::onTaskChecked(int taskId, bool checked)
{
    Q_UNUSED(taskId)
    if (checked) m_doneTasks = qMin(m_doneTasks+1, m_totalTasks);
    else         m_doneTasks = qMax(m_doneTasks-1, 0);
    updateProgress();
}

void OnboardingPage::updateProgress()
{
    m_progressLabel->setText(QString("%1 / %2 tasks completed").arg(m_doneTasks).arg(m_totalTasks));
    int pct = m_totalTasks > 0 ? (m_doneTasks * 100 / m_totalTasks) : 0;
    m_progressBar->setValue(pct);
}
