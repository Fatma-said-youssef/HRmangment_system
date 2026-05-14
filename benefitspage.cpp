#include "benefitspage.h"

BenefitsPage::BenefitsPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void BenefitsPage::setupUi()
{
    setObjectName("benefitsPage");
    setStyleSheet("QWidget#benefitsPage{background:#F8FAFC;}");

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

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
    auto *pageTitle = new QLabel("Benefits & Compensation", container);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("View your total compensation package and benefits", container);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle); titleCol->addWidget(pageSub); titleCol->setSpacing(2);

    auto *enrollBtn = new QPushButton("📋  Manage Enrollment", container);
    enrollBtn->setFixedHeight(40);
    enrollBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:8px;"
                             "padding:0 18px;font-size:13px;font-weight:bold;");
    enrollBtn->setCursor(Qt::PointingHandCursor);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(enrollBtn);
    layout->addLayout(headerRow);

    // ── Total compensation summary ──
    layout->addWidget(buildSummaryBar());

    // ── Tabs ──
    auto *tabWidget = new QTabWidget(container);
    tabWidget->setStyleSheet(R"(
        QTabWidget::pane{border:none;background:transparent;}
        QTabBar::tab{padding:10px 24px;font-size:13px;color:#64748B;
                     border:2px solid transparent;background:transparent;
                     border-radius:8px;}
        QTabBar::tab:selected{background:white;color:#2563EB;font-weight:bold;
                              border:2px solid #E8ECF2;}
        QTabBar{background:transparent;}
    )");

    // Overview tab
    auto *overviewTab = new QWidget();
    auto *ovLayout    = new QVBoxLayout(overviewTab);
    ovLayout->setContentsMargins(0,16,0,0);
    ovLayout->setSpacing(14);

    auto *grid = new QGridLayout();
    grid->setSpacing(14);

    struct Benefit {
        QString icon, bg, title, desc, amount, pct;
    };
    QVector<Benefit> benefits = {
        {"❤","#FEE2E2","Health Insurance",        "Comprehensive medical, dental, and vision","$12,000","8.0%"},
        {"📈","#DCFCE7","Retirement 401(k)",       "Company match up to 6% of salary",          "$7,200", "4.8%"},
        {"☂","#DBEAFE","Life Insurance",           "2x annual salary coverage",                  "$2,400", "1.6%"},
        {"🎓","#EDE9FE","Professional Development","Annual learning and conference budget",       "$3,000", "2.0%"},
        {"🚗","#FEF3C7","Commuter Benefits",       "Pre-tax commuting and parking allowance",    "$1,800", "1.2%"},
        {"💙","#FCE7F3","Wellness Program",        "Gym membership and wellness activities",     "$1,200", "0.8%"},
        {"🏠","#DBEAFE","Remote Work Stipend",     "Annual home office equipment budget",        "$1,500", "1.0%"},
        {"🛡","#DCFCE7","Disability Insurance",    "Short and long-term disability coverage",    "$1,800", "1.2%"},
    };

    for (int i = 0; i < benefits.size(); i++) {
        const auto &b = benefits[i];
        grid->addWidget(buildBenefitCard(b.icon, b.bg, b.title, b.desc, b.amount, b.pct),
                        i/3, i%3);
    }
    ovLayout->addLayout(grid);
    tabWidget->addTab(overviewTab, "Overview");

    // Detailed tab (simplified)
    auto *detailTab = new QWidget();
    auto *dtLayout  = new QVBoxLayout(detailTab);
    dtLayout->setContentsMargins(0,16,0,0);
    auto *dtLbl = new QLabel("Detailed compensation breakdown will appear here.", detailTab);
    dtLbl->setStyleSheet("font-size:13px;color:#64748B;");
    dtLbl->setAlignment(Qt::AlignCenter);
    dtLayout->addStretch();
    dtLayout->addWidget(dtLbl);
    dtLayout->addStretch();
    tabWidget->addTab(detailTab, "Detailed View");

    layout->addWidget(tabWidget);
    layout->addStretch();
}

QWidget *BenefitsPage::buildSummaryBar()
{
    auto *card = new QFrame(this);
    card->setObjectName("summaryCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(24,20,24,20);
    layout->setSpacing(12);

    // Total row
    auto *totRow = new QHBoxLayout();
    auto *totLbl = new QLabel("Total Compensation Package", card);
    totLbl->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    auto *totVal = new QLabel("$150,900", card);
    totVal->setStyleSheet("font-size:20px;font-weight:bold;color:#2563EB;");
    totRow->addWidget(totLbl); totRow->addStretch(); totRow->addWidget(totVal);
    layout->addLayout(totRow);

    // Progress bar
    auto *barBg = new QFrame(card);
    barBg->setFixedHeight(12);
    barBg->setStyleSheet("background:#E8ECF2;border-radius:6px;");

    auto *barLayout = new QHBoxLayout(barBg);
    barLayout->setContentsMargins(0,0,0,0); barLayout->setSpacing(0);

    auto *salaryBar = new QFrame(barBg);
    salaryBar->setStyleSheet("background:#2563EB;border-radius:6px 0 0 6px;");
    salaryBar->setFixedHeight(12);

    auto *bensBar = new QFrame(barBg);
    bensBar->setStyleSheet("background:#16A34A;border-radius:0 6px 6px 0;");
    bensBar->setFixedHeight(12);

    // 80% salary, 20% benefits (approximate)
    barLayout->addWidget(salaryBar, 80);
    barLayout->addWidget(bensBar, 20);
    layout->addWidget(barBg);

    // Legend
    auto *legRow = new QHBoxLayout();
    auto *leg1 = new QLabel("■  Base Salary ($120,000)", card);
    leg1->setStyleSheet("color:#2563EB;font-size:12px;");
    auto *leg2 = new QLabel("■  Benefits ($30,900)", card);
    leg2->setStyleSheet("color:#16A34A;font-size:12px;");
    legRow->addWidget(leg1); legRow->addSpacing(20); legRow->addWidget(leg2); legRow->addStretch();
    layout->addLayout(legRow);

    card->setStyleSheet("QFrame#summaryCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}

QWidget *BenefitsPage::buildBenefitCard(const QString &icon, const QString &iconBg,
                                         const QString &title, const QString &desc,
                                         const QString &amount, const QString &pct)
{
    auto *card = new QFrame(this);
    card->setObjectName("benefitCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18,16,18,16);
    layout->setSpacing(8);

    // Top row: icon + amount
    auto *topRow = new QHBoxLayout();
    auto *ic = new QLabel(icon, card);
    ic->setFixedSize(40,40);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QString("background:%1;border-radius:10px;font-size:20px;").arg(iconBg));

    auto *amtCol = new QVBoxLayout();
    amtCol->setSpacing(1);
    amtCol->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    auto *amtLbl = new QLabel(amount, card);
    amtLbl->setStyleSheet("font-size:18px;font-weight:bold;color:#1E293B;");
    amtLbl->setAlignment(Qt::AlignRight);
    auto *pctLbl = new QLabel(pct + " of total", card);
    pctLbl->setStyleSheet("font-size:10px;color:#94A3B8;");
    pctLbl->setAlignment(Qt::AlignRight);
    amtCol->addWidget(amtLbl); amtCol->addWidget(pctLbl);

    topRow->addWidget(ic);
    topRow->addStretch();
    topRow->addLayout(amtCol);
    layout->addLayout(topRow);

    auto *titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");

    auto *descLbl = new QLabel(desc, card);
    descLbl->setStyleSheet("font-size:11px;color:#64748B;");
    descLbl->setWordWrap(true);

    layout->addWidget(titleLbl);
    layout->addWidget(descLbl);

    card->setStyleSheet("QFrame#benefitCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}
