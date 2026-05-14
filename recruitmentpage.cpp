#include "recruitmentpage.h"
#include <QScrollArea>
#include <QInputDialog>

RecruitmentPage::RecruitmentPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void RecruitmentPage::setupUi()
{
    setObjectName("recruitPage");
    setStyleSheet("QWidget#recruitPage{background:#F8FAFC;}");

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
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Recruitment & ATS", container);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Manage job openings and track candidates", container);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    auto *createBtn = new QPushButton("➕ Create Job Posting", container);
    createBtn->setFixedHeight(40);
    createBtn->setStyleSheet("background:#1E293B;color:white;border:none;border-radius:8px;"
                             "padding:0 18px;font-size:13px;font-weight:bold;");
    createBtn->setCursor(Qt::PointingHandCursor);
    connect(createBtn, &QPushButton::clicked, this, &RecruitmentPage::onCreateJobPosting);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(createBtn);
    layout->addLayout(headerRow);

    // ── Job cards ──
    auto *jobRow = new QHBoxLayout();
    jobRow->setSpacing(14);
    jobRow->addWidget(buildJobCard("Senior Frontend Developer", "Engineering", 2, 24));
    jobRow->addWidget(buildJobCard("Product Manager",           "Product",     1, 18));
    jobRow->addWidget(buildJobCard("Sales Executive",           "Sales",       3, 31));
    layout->addLayout(jobRow);

    // ── Pipeline section ──
    m_pipelineContainer = buildPipelineSection("Senior Frontend Developer");
    layout->addWidget(m_pipelineContainer);
    layout->addStretch();
}

QWidget *RecruitmentPage::buildJobCard(const QString &title, const QString &dept,
                                       int openings, int applicants)
{
    auto *card = new QFrame(this);
    card->setObjectName("jobCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20,18,20,18);
    layout->setSpacing(10);

    auto *titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");

    auto *deptRow = new QHBoxLayout();
    auto *deptLbl = new QLabel("🏢 " + dept, card);
    deptLbl->setStyleSheet("font-size:11px;color:#64748B;");
    deptRow->addWidget(deptLbl);
    deptRow->addStretch();

    auto *statsLayout = new QGridLayout();
    statsLayout->setSpacing(4);
    auto *oL  = new QLabel("Openings",   card); oL->setStyleSheet("font-size:11px;color:#64748B;");
    auto *oV  = new QLabel(QString::number(openings), card); oV->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
    auto *aL  = new QLabel("Applicants", card); aL->setStyleSheet("font-size:11px;color:#64748B;");
    auto *aV  = new QLabel(QString::number(applicants), card);
    aV->setStyleSheet("font-size:13px;font-weight:bold;color:#2563EB;");
    statsLayout->addWidget(oL, 0, 0); statsLayout->addWidget(oV, 0, 1);
    statsLayout->addWidget(aL, 1, 0); statsLayout->addWidget(aV, 1, 1);

    auto *viewBtn = new QPushButton("View Pipeline", card);
    viewBtn->setStyleSheet("background:transparent;border:1px solid #CBD5E0;border-radius:7px;"
                           "padding:7px;font-size:12px;color:#334155;");
    viewBtn->setCursor(Qt::PointingHandCursor);
    connect(viewBtn, &QPushButton::clicked, this, [this, title](){ onViewPipeline(title); });

    layout->addWidget(titleLbl);
    layout->addLayout(deptRow);
    layout->addLayout(statsLayout);
    layout->addWidget(viewBtn);

    card->setStyleSheet("QFrame#jobCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}

QWidget *RecruitmentPage::buildPipelineSection(const QString &jobTitle)
{
    auto *card = new QFrame(this);
    card->setObjectName("pipelineCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20,18,20,18);
    layout->setSpacing(14);

    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *tLbl = new QLabel(jobTitle + " Pipeline", card);
    tLbl->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    auto *sLbl = new QLabel("Track candidates through the hiring process", card);
    sLbl->setStyleSheet("font-size:11px;color:#94A3B8;");
    titleCol->addWidget(tLbl); titleCol->addWidget(sLbl); titleCol->setSpacing(2);

    auto *legRow = new QHBoxLayout();
    auto *leg1 = new QLabel("● High Score (90+)", card); leg1->setStyleSheet("color:#16A34A;font-size:11px;");
    auto *leg2 = new QLabel("● Good (80-89)", card); leg2->setStyleSheet("color:#2563EB;font-size:11px;");
    legRow->addWidget(leg1); legRow->addSpacing(12); legRow->addWidget(leg2);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addLayout(legRow);
    layout->addLayout(headerRow);

    // Stages row
    QStringList stages = {"Sourced","Applied","Interviewing","Technical Test","Offer","Hired"};
    QVector<int> counts = {2,2,1,1,1,1};

    struct Candidate {
        QString initials, name, location; int exp, score;
        QStringList skills; QString color; int stage;
    };
    QVector<Candidate> candidates = {
        {"AT","Alex Thompson",  "San Francisco, CA",7,92,{"React","TypeScript","Node.js"},"#1E40AF",0},
        {"MG","Maria Garcia",   "Austin, TX",       6,88,{"React","Vue"},"#065F46",             0},
        {"JW","James Wilson",   "Seattle, WA",      5,85,{"React","Angular","AWS"},"#1E40AF",    1},
        {"SL","Sophia Lee",     "New York, NY",     8,91,{"React","Next.js"},"#065F46",          1},
        {"RC","Robert Chen",    "San Francisco, CA",6,89,{"React","Next.js","MongoDB"},"#1E40AF",2},
        {"ED","Emily Davis",    "Boston, MA",       7,94,{"React","TypeScript","Docker"},"#065F46",3},
        {"DK","David Kim",      "San Francisco, CA",9,96,{"React","TypeScript","AWS"},"#1E40AF", 4},
        {"LA","Lisa Anderson",  "Chicago, IL",      7,93,{"React","Vue","Node.js"},"#065F46",    5},
    };

    auto *stagesScroll = new QScrollArea(card);
    stagesScroll->setWidgetResizable(true);
    stagesScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    stagesScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    stagesScroll->setFrameShape(QFrame::NoFrame);

    auto *stagesContainer = new QWidget();
    auto *stagesRow = new QHBoxLayout(stagesContainer);
    stagesRow->setContentsMargins(0,0,0,0);
    stagesRow->setSpacing(12);

    for (int s = 0; s < stages.size(); s++) {
        auto *col = new QWidget(stagesContainer);
        col->setFixedWidth(160);
        auto *colLayout = new QVBoxLayout(col);
        colLayout->setContentsMargins(0,0,0,0);
        colLayout->setSpacing(8);

        // Stage header
        auto *stageHeader = new QHBoxLayout();
        auto *stageLbl = new QLabel(stages[s], col);
        stageLbl->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
        auto *cntLbl = new QLabel(QString::number(counts[s]), col);
        cntLbl->setStyleSheet(s == stages.size()-1 ?
            "background:#16A34A;color:white;border-radius:9px;padding:0 6px;font-size:11px;font-weight:bold;" :
            "background:#F1F5F9;color:#64748B;border-radius:9px;padding:0 6px;font-size:11px;");
        cntLbl->setFixedHeight(18);
        cntLbl->setAlignment(Qt::AlignCenter);
        stageHeader->addWidget(stageLbl);
        stageHeader->addStretch();
        stageHeader->addWidget(cntLbl);
        colLayout->addLayout(stageHeader);

        for (const auto &c : candidates) {
            if (c.stage != s) continue;
            colLayout->addWidget(buildCandidateCard(c.initials, c.name,
                c.exp, c.score, c.location, c.skills, c.color));
        }
        colLayout->addStretch();
        stagesRow->addWidget(col);
    }

    stagesScroll->setWidget(stagesContainer);
    stagesScroll->setFixedHeight(260);
    layout->addWidget(stagesScroll);

    card->setStyleSheet("QFrame#pipelineCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}

QWidget *RecruitmentPage::buildCandidateCard(const QString &initials, const QString &name,
                                              int exp, int score, const QString &location,
                                              const QStringList &skills, const QString &color)
{
    auto *card = new QFrame(this);
    card->setObjectName("candCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(10,10,10,10);
    layout->setSpacing(5);

    // Avatar + name
    auto *topRow = new QHBoxLayout();
    auto *av = new QLabel(initials, card);
    av->setFixedSize(28,28);
    av->setAlignment(Qt::AlignCenter);
    av->setStyleSheet(QString("background:%1;border-radius:14px;color:white;"
                              "font-size:10px;font-weight:bold;").arg(color));
    auto *nameCol = new QVBoxLayout();
    nameCol->setSpacing(0);
    auto *nLbl = new QLabel(name, card);
    nLbl->setStyleSheet("font-size:11px;font-weight:bold;color:#1E293B;");
    nLbl->setWordWrap(true);
    auto *eLbl = new QLabel(QString("%1 years").arg(exp), card);
    eLbl->setStyleSheet("font-size:10px;color:#94A3B8;");
    nameCol->addWidget(nLbl); nameCol->addWidget(eLbl);
    topRow->addWidget(av);
    topRow->addLayout(nameCol);
    layout->addLayout(topRow);

    // Score
    QString scoreColor = score >= 90 ? "#16A34A" : "#2563EB";
    auto *scoreLbl = new QLabel(QString("★ Score: %1/100").arg(score), card);
    scoreLbl->setStyleSheet(QString("font-size:10px;font-weight:bold;color:%1;").arg(scoreColor));
    layout->addWidget(scoreLbl);

    // Location
    auto *locLbl = new QLabel("📍 " + location, card);
    locLbl->setStyleSheet("font-size:10px;color:#64748B;");
    locLbl->setWordWrap(true);
    layout->addWidget(locLbl);

    // Skills
    auto *skillsRow = new QHBoxLayout();
    skillsRow->setSpacing(3);
    skillsRow->setContentsMargins(0,0,0,0);
    int shown = 0;
    for (const QString &skill : skills) {
        if (shown++ >= 2) break;
        auto *tag = new QLabel(skill, card);
        tag->setStyleSheet("background:#F1F5F9;color:#475569;border-radius:4px;"
                           "padding:1px 5px;font-size:9px;");
        skillsRow->addWidget(tag);
    }
    skillsRow->addStretch();
    layout->addLayout(skillsRow);

    card->setStyleSheet("QFrame#candCard{background:#F8FAFC;border:1px solid #E8ECF2;border-radius:8px;}");
    return card;
}

void RecruitmentPage::onCreateJobPosting()
{
    // Could open a full dialog; simplified here
}

void RecruitmentPage::onViewPipeline(const QString &job)
{
    Q_UNUSED(job)
}
