#include "performancepage.h"
#include <QHeaderView>
#include <QScrollArea>

PerformancePage::PerformancePage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

QString PerformancePage::makeStars(double rating)
{
    QString s;
    int full = (int)rating;
    for (int i = 0; i < 5; i++)
        s += (i < full) ? "★" : "☆";
    return s;
}

void PerformancePage::setupUi()
{
    setObjectName("perfPage");
    setStyleSheet("QWidget#perfPage{background:#F8FAFC;}");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32,28,32,28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Performance Management", this);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Track employee performance, reviews, and goal achievements", this);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    auto *goalBtn = new QPushButton("🎯 Add Goal", this);
    goalBtn->setFixedHeight(38);
    goalBtn->setStyleSheet("border:1px solid #CBD5E0;background:white;border-radius:8px;"
                           "padding:0 16px;font-size:13px;color:#334155;");
    auto *reviewBtn = new QPushButton("➕ New Review", this);
    reviewBtn->setFixedHeight(38);
    reviewBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:8px;"
                             "padding:0 16px;font-size:13px;font-weight:bold;");
    reviewBtn->setCursor(Qt::PointingHandCursor);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(goalBtn);
    headerRow->addSpacing(8);
    headerRow->addWidget(reviewBtn);
    mainLayout->addLayout(headerRow);

    // ── Stat cards ──
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(14);
    statsRow->addWidget(buildStatCard("Completed Reviews","2","this quarter","✅","#DCFCE7"));
    statsRow->addWidget(buildStatCard("Pending Reviews",  "1","awaiting completion","⏳","#FEF3C7"));
    statsRow->addWidget(buildStatCard("Average Rating",   "4.7","out of 5.0","⭐","#FEF3C7"));
    statsRow->addWidget(buildStatCard("Goals On Track",   "3","of 4 total","🎯","#EDE9FE"));
    mainLayout->addLayout(statsRow);

    // ── Tabs ──
    auto *tabWidget = new QTabWidget(this);
    tabWidget->setStyleSheet(R"(
        QTabWidget::pane{border:1px solid #E8ECF2;border-radius:12px;background:white;}
        QTabBar::tab{padding:10px 20px;font-size:13px;color:#64748B;
                     border:1px solid #E8ECF2;background:#F8FAFC;
                     border-bottom:none;border-radius:8px 8px 0 0;}
        QTabBar::tab:selected{background:white;color:#2563EB;font-weight:bold;}
    )");

    auto *revTab   = new QWidget(); setupReviewsTab(revTab);
    auto *goalsTab = new QWidget(); setupGoalsTab(goalsTab);

    tabWidget->addTab(revTab,   "Performance Reviews");
    tabWidget->addTab(goalsTab, "Goals & OKRs");
    mainLayout->addWidget(tabWidget);
}

QWidget *PerformancePage::buildStatCard(const QString &title, const QString &value,
                                        const QString &sub, const QString &icon,
                                        const QString &color)
{
    auto *card = new QFrame(this);
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(16,14,16,14);
    layout->setSpacing(3);

    auto *topRow = new QHBoxLayout();
    auto *tLbl = new QLabel(title, card);
    tLbl->setStyleSheet("font-size:11px;color:#64748B;font-weight:500;");
    auto *ic = new QLabel(icon, card);
    ic->setFixedSize(26,26);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QString("background:%1;border-radius:6px;").arg(color));
    topRow->addWidget(tLbl);
    topRow->addStretch();
    topRow->addWidget(ic);

    auto *valLbl = new QLabel(value, card);
    valLbl->setStyleSheet("font-size:26px;font-weight:bold;color:#1E293B;");
    auto *sLbl = new QLabel(sub, card);
    sLbl->setStyleSheet("font-size:10px;color:#94A3B8;");

    layout->addLayout(topRow);
    layout->addWidget(valLbl);
    layout->addWidget(sLbl);
    card->setStyleSheet("QFrame{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
    return card;
}

void PerformancePage::setupReviewsTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20,16,20,16);
    layout->setSpacing(12);

    auto *titleRow = new QHBoxLayout();
    auto *hdr = new QVBoxLayout();
    auto *t = new QLabel("Performance Reviews", tab);
    t->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    auto *s = new QLabel("Track and manage employee performance reviews", tab);
    s->setStyleSheet("font-size:11px;color:#94A3B8;");
    hdr->addWidget(t); hdr->addWidget(s); hdr->setSpacing(2);
    titleRow->addLayout(hdr);
    titleRow->addStretch();
    layout->addLayout(titleRow);

    m_reviewsTable = new QTableWidget(tab);
    m_reviewsTable->setColumnCount(8);
    m_reviewsTable->setHorizontalHeaderLabels(
        {"Employee","Designation","Review Cycle","Review Type","Status","Rating","Reviewer","Actions"});
    m_reviewsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_reviewsTable->verticalHeader()->setVisible(false);
    m_reviewsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_reviewsTable->setShowGrid(false);
    m_reviewsTable->setFocusPolicy(Qt::NoFocus);
    m_reviewsTable->setStyleSheet(R"(
        QTableWidget{border:none;font-size:12px;color:#334155;background:white;}
        QHeaderView::section{background:#F8FAFC;border:none;border-bottom:1px solid #E8ECF2;
                             padding:8px;font-size:11px;font-weight:bold;color:#64748B;}
        QTableWidget::item{padding:10px 8px;border-bottom:1px solid #F1F5F9;}
        QTableWidget::item:selected{background:#EEF2FF;color:#1E293B;}
    )");

    struct Review { QString name,empId,designation,cycle,type,status,reviewer; double rating; };
    QVector<Review> reviews = {
        {"Jane Smith",   "EMP001","Senior Full Stack Developer","Q1 2026","Quarterly Review","completed",  "Sarah Wilson", 4.5},
        {"Michael Chen", "EMP002","DevOps Engineer",            "Q1 2026","Quarterly Review","in-progress","Sarah Wilson", 0},
        {"Sarah Wilson", "EMP003","Engineering Manager",        "Q1 2026","Quarterly Review","pending",    "David Brown",  0},
        {"David Brown",  "EMP004","Product Manager",            "Annual 2025","Annual Review","completed", "CEO",          4.8},
    };

    m_reviewsTable->setRowCount(reviews.size());
    for (int i = 0; i < reviews.size(); i++) {
        const auto &r = reviews[i];
        m_reviewsTable->setRowHeight(i, 54);

        auto *empW = new QWidget();
        auto *el = new QVBoxLayout(empW);
        el->setContentsMargins(4,2,4,2); el->setSpacing(1);
        auto *nL = new QLabel(r.name, empW);
        nL->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
        auto *iL = new QLabel(r.empId, empW);
        iL->setStyleSheet("font-size:10px;color:#94A3B8;");
        el->addWidget(nL); el->addWidget(iL);
        m_reviewsTable->setCellWidget(i, 0, empW);

        m_reviewsTable->setItem(i, 1, new QTableWidgetItem(r.designation));
        m_reviewsTable->setItem(i, 2, new QTableWidgetItem(r.cycle));
        m_reviewsTable->setItem(i, 3, new QTableWidgetItem(r.type));

        // Status
        auto *sw = new QWidget();
        auto *sl = new QHBoxLayout(sw);
        sl->setContentsMargins(4,0,4,0);
        auto *badge = new QLabel(r.status, sw);
        badge->setAlignment(Qt::AlignCenter);
        badge->setFixedHeight(22);
        QString bs;
        if      (r.status=="completed")   bs="background:#DCFCE7;color:#166534;";
        else if (r.status=="in-progress") bs="background:#FEF3C7;color:#92400E;";
        else                              bs="background:#F1F5F9;color:#64748B;";
        badge->setStyleSheet(bs+"border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        sl->addWidget(badge);
        m_reviewsTable->setCellWidget(i, 4, sw);

        // Rating stars
        if (r.rating > 0) {
            auto *rw = new QWidget();
            auto *rl = new QHBoxLayout(rw);
            rl->setContentsMargins(4,0,4,0);
            auto *stars = new QLabel(QString::number(r.rating,'f',1) + " " + makeStars(r.rating), rw);
            stars->setStyleSheet("color:#F59E0B;font-size:13px;");
            rl->addWidget(stars);
            m_reviewsTable->setCellWidget(i, 5, rw);
        } else {
            m_reviewsTable->setItem(i, 5, new QTableWidgetItem("—"));
        }

        m_reviewsTable->setItem(i, 6, new QTableWidgetItem(r.reviewer));

        auto *aw = new QWidget();
        auto *al = new QHBoxLayout(aw);
        al->setContentsMargins(4,0,4,0);
        auto *viewBtn = new QPushButton("View Details", aw);
        viewBtn->setStyleSheet("color:#2563EB;border:none;background:transparent;font-size:12px;font-weight:bold;");
        viewBtn->setCursor(Qt::PointingHandCursor);
        al->addWidget(viewBtn);
        m_reviewsTable->setCellWidget(i, 7, aw);
    }

    layout->addWidget(m_reviewsTable);
}

void PerformancePage::setupGoalsTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20,16,20,16);
    layout->setSpacing(12);

    auto *title = new QLabel("Goals & OKRs", tab);
    title->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    layout->addWidget(title);

    struct Goal { QString title, owner, deadline, status; int progress; };
    QVector<Goal> goals = {
        {"Launch new employee portal",       "Engineering Team","Mar 31, 2026","on-track",   75},
        {"Reduce time-to-hire by 20%",       "HR Team",         "Jun 30, 2026","on-track",   45},
        {"Complete Q1 performance reviews",  "All Managers",    "Apr 15, 2026","at-risk",    30},
        {"Implement new payroll system",     "Finance Team",    "May 31, 2026","completed",  100},
    };

    for (const auto &g : goals) {
        auto *card = new QFrame(tab);
        auto *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16,14,16,14);
        cl->setSpacing(8);

        auto *topRow = new QHBoxLayout();
        auto *titleLbl = new QLabel(g.title, card);
        titleLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");

        auto *badge = new QLabel(g.status, card);
        badge->setAlignment(Qt::AlignCenter);
        badge->setFixedHeight(22);
        QString bs;
        if      (g.status=="completed") bs="background:#DCFCE7;color:#166534;";
        else if (g.status=="on-track")  bs="background:#DBEAFE;color:#1E40AF;";
        else                            bs="background:#FEF3C7;color:#92400E;";
        badge->setStyleSheet(bs+"border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        topRow->addWidget(titleLbl);
        topRow->addStretch();
        topRow->addWidget(badge);
        cl->addLayout(topRow);

        auto *metaRow = new QHBoxLayout();
        auto *ownerLbl = new QLabel("👤 " + g.owner, card);
        ownerLbl->setStyleSheet("font-size:11px;color:#64748B;");
        auto *deadlineLbl = new QLabel("📅 " + g.deadline, card);
        deadlineLbl->setStyleSheet("font-size:11px;color:#64748B;");
        metaRow->addWidget(ownerLbl);
        metaRow->addSpacing(16);
        metaRow->addWidget(deadlineLbl);
        metaRow->addStretch();
        cl->addLayout(metaRow);

        // Progress bar
        auto *progRow = new QHBoxLayout();
        auto *barBg = new QFrame(card);
        barBg->setFixedHeight(6);
        barBg->setStyleSheet("background:#E8ECF2;border-radius:3px;");
        auto *barFill = new QFrame(barBg);
        barFill->setFixedHeight(6);
        barFill->setStyleSheet("background:#2563EB;border-radius:3px;");
        // We set it after layout (approximate)
        auto *pctLbl = new QLabel(QString("%1%").arg(g.progress), card);
        pctLbl->setStyleSheet("font-size:11px;color:#64748B;min-width:32px;");
        pctLbl->setAlignment(Qt::AlignRight);
        progRow->addWidget(barBg, 1);
        progRow->addWidget(pctLbl);
        cl->addLayout(progRow);

        // Update bar fill width after show
        barBg->setFixedWidth(400);
        barFill->setFixedWidth(qMax(4, g.progress * 400 / 100));

        card->setStyleSheet("QFrame{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
        layout->addWidget(card);
    }
    layout->addStretch();
}
