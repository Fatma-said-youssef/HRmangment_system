#include "dashboardpage.h"
#include <QFont>
#include <QScrollArea>
#include <QDateTime>

// ── StatCard ──────────────────────────────────────────────────────────────────
StatCard::StatCard(const QString &title, const QString &value,
                   const QString &icon,  const QString &change,
                   bool positive, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("statCard");
    setFrameShape(QFrame::StyledPanel);
    setMinimumWidth(160);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(4);

    // Top row: value + icon
    auto *topRow = new QHBoxLayout();
    auto *valLbl = new QLabel(value, this);
    valLbl->setObjectName("statValue");
    auto *iconLbl = new QLabel(icon, this);
    iconLbl->setObjectName("statIcon");
    iconLbl->setFixedSize(36, 36);
    iconLbl->setAlignment(Qt::AlignCenter);
    topRow->addWidget(valLbl);
    topRow->addStretch();
    topRow->addWidget(iconLbl);

    // Title
    auto *titleLbl = new QLabel(title, this);
    titleLbl->setObjectName("statTitle");

    // Change badge
    auto *changeLbl = new QLabel((positive ? "▲ " : "▼ ") + change, this);
    changeLbl->setObjectName(positive ? "statChangePos" : "statChangeNeg");

    layout->addLayout(topRow);
    layout->addWidget(titleLbl);
    layout->addWidget(changeLbl);

    setStyleSheet(R"(
        QFrame#statCard {
            background: #FFFFFF;
            border: 1px solid #E8ECF2;
            border-radius: 12px;
        }
        QLabel#statValue {
            font-size: 28px;
            font-weight: bold;
            color: #1E293B;
        }
        QLabel#statIcon {
            background: #EEF2FF;
            border-radius: 8px;
            font-size: 18px;
        }
        QLabel#statTitle {
            font-size: 12px;
            color: #64748B;
            font-weight: 500;
        }
        QLabel#statChangePos {
            font-size: 11px;
            color: #16A34A;
            font-weight: 500;
        }
        QLabel#statChangeNeg {
            font-size: 11px;
            color: #DC2626;
            font-weight: 500;
        }
    )");
}

// ── DashboardPage ─────────────────────────────────────────────────────────────
DashboardPage::DashboardPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void DashboardPage::setupUi()
{
    setObjectName("dashboardPage");
    setStyleSheet("QWidget#dashboardPage { background: #F8FAFC; }");

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *container = new QWidget();
    scroll->setWidget(container);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(scroll);

    auto *layout = new QVBoxLayout(container);
    layout->setContentsMargins(32, 28, 32, 28);
    layout->setSpacing(24);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Dashboard", container);
    pageTitle->setObjectName("pageTitle");
    auto *pageSub   = new QLabel(
        QString("Welcome back, John Doe  •  %1")
            .arg(QDateTime::currentDateTime().toString("dddd, MMMM d, yyyy")),
        container);
    pageSub->setObjectName("pageSub");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    auto *todayBtn = new QPushButton("📋  Today's Report", container);
    todayBtn->setObjectName("primaryBtn");
    todayBtn->setFixedHeight(40);
    todayBtn->setCursor(Qt::PointingHandCursor);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(todayBtn);
    layout->addLayout(headerRow);

    // ── Stat cards ──
    auto *statsGrid = new QGridLayout();
    statsGrid->setSpacing(14);

    struct CardData { QString title, value, icon, change; bool pos; };
    QVector<CardData> cards = {
        {"Total Employees",  "452", "👥", "2 new employees added!",   true},
        {"On Time",          "360", "⏱", "-10% Less than yesterday",  false},
        {"Absent",           "30",  "☁", "+3% Increase than yesterday",false},
        {"Late Arrival",     "62",  "⏰", "+3% Increase than yesterday",false},
        {"Early Departures", "6",   "🌙", "-10% Less than yesterday",  true},
        {"Time-off",         "42",  "📅", "2% Increase than yesterday", true},
    };

    int col = 0, row = 0;
    for (const auto &c : cards) {
        auto *card = new StatCard(c.title, c.value, c.icon, c.change, c.pos, container);
        statsGrid->addWidget(card, row, col);
        col++;
        if (col == 3) { col = 0; row++; }
    }
    layout->addLayout(statsGrid);

    // ── Quick Actions + Activity ──
    auto *midRow = new QHBoxLayout();
    midRow->setSpacing(16);
    midRow->addWidget(buildQuickActions(), 1);
    midRow->addWidget(buildRecentActivity(), 1);
    layout->addLayout(midRow);

    // ── Attendance Chart (bar visual) ──
    layout->addWidget(buildAttendanceChart());
    layout->addStretch();

    setStyleSheet(styleSheet() + R"(
        QLabel#pageTitle {
            font-size: 22px;
            font-weight: bold;
            color: #1E293B;
        }
        QLabel#pageSub {
            font-size: 12px;
            color: #94A3B8;
        }
        QPushButton#primaryBtn {
            background: #2563EB;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 0 18px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton#primaryBtn:hover { background: #1D4ED8; }
    )");
}

QWidget *DashboardPage::buildQuickActions()
{
    auto *card = new QFrame(this);
    card->setObjectName("infoCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(10);

    auto *title = new QLabel("Quick Actions", card);
    title->setObjectName("cardTitle");
    layout->addWidget(title);

    struct Action { QString icon, label, color; };
    QVector<Action> actions = {
        {"➕", "Add New Employee",    "#DBEAFE"},
        {"📋", "Process Payroll",      "#D1FAE5"},
        {"📢", "Post Announcement",    "#FEF3C7"},
        {"📊", "Generate Report",      "#EDE9FE"},
        {"✅", "Approve Leave Request","#DCFCE7"},
        {"👔", "Schedule Interview",   "#FEE2E2"},
    };

    auto *grid = new QGridLayout();
    grid->setSpacing(8);
    int c = 0, r = 0;
    for (const auto &a : actions) {
        auto *btn = new QPushButton(card);
        btn->setObjectName("actionBtn");
        btn->setCursor(Qt::PointingHandCursor);
        auto *bLayout = new QVBoxLayout(btn);
        bLayout->setContentsMargins(10, 10, 10, 10);
        bLayout->setSpacing(4);
        auto *ic = new QLabel(a.icon, btn);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QString("font-size:20px; background:%1; border-radius:8px; padding:4px;").arg(a.color));
        ic->setFixedHeight(36);
        auto *lb = new QLabel(a.label, btn);
        lb->setAlignment(Qt::AlignCenter);
        lb->setWordWrap(true);
        lb->setStyleSheet("font-size:10px; color:#475569;");
        bLayout->addWidget(ic);
        bLayout->addWidget(lb);
        btn->setStyleSheet(R"(
            QPushButton#actionBtn {
                background: #F8FAFC;
                border: 1px solid #E8ECF2;
                border-radius: 10px;
            }
            QPushButton#actionBtn:hover { background: #F1F5F9; }
        )");
        grid->addWidget(btn, r, c);
        c++; if (c == 2) { c = 0; r++; }
    }
    layout->addLayout(grid);

    card->setStyleSheet(R"(
        QFrame#infoCard {
            background: #FFFFFF;
            border: 1px solid #E8ECF2;
            border-radius: 12px;
        }
        QLabel#cardTitle {
            font-size: 14px;
            font-weight: bold;
            color: #1E293B;
        }
    )");
    return card;
}

QWidget *DashboardPage::buildRecentActivity()
{
    auto *card = new QFrame(this);
    card->setObjectName("infoCard2");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(8);

    auto *title = new QLabel("Recent Activity", card);
    title->setObjectName("cardTitle2");
    layout->addWidget(title);

    struct Activity { QString icon, text, time, color; };
    QVector<Activity> acts = {
        {"✅", "Jane Smith checked in at 09:15 AM",           "2 min ago",  "#D1FAE5"},
        {"📋", "Leave request from Michael Chen — approved",   "15 min ago", "#DBEAFE"},
        {"👤", "New employee Emma Davis added to Engineering", "1 hr ago",   "#EDE9FE"},
        {"💰", "Payroll processed for December 2025",          "2 hrs ago",  "#FEF3C7"},
        {"⚠",  "David Brown late arrival recorded",            "3 hrs ago",  "#FEE2E2"},
        {"📊", "Q4 performance reviews due in 3 days",         "Today",      "#F0FDF4"},
    };

    for (const auto &a : acts) {
        auto *row = new QHBoxLayout();
        row->setSpacing(10);
        auto *ic = new QLabel(a.icon, card);
        ic->setFixedSize(30, 30);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QString("background:%1; border-radius:6px; font-size:13px;").arg(a.color));
        auto *txt = new QLabel(a.text, card);
        txt->setWordWrap(true);
        txt->setStyleSheet("font-size:11px; color:#334155;");
        auto *timeLbl = new QLabel(a.time, card);
        timeLbl->setStyleSheet("font-size:10px; color:#94A3B8;");
        timeLbl->setFixedWidth(65);
        timeLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        row->addWidget(ic);
        row->addWidget(txt, 1);
        row->addWidget(timeLbl);
        layout->addLayout(row);

        auto *sep = new QFrame(card);
        sep->setFrameShape(QFrame::HLine);
        sep->setStyleSheet("color: #F1F5F9;");
        layout->addWidget(sep);
    }

    card->setStyleSheet(R"(
        QFrame#infoCard2 {
            background: #FFFFFF;
            border: 1px solid #E8ECF2;
            border-radius: 12px;
        }
        QLabel#cardTitle2 {
            font-size: 14px;
            font-weight: bold;
            color: #1E293B;
            margin-bottom: 6px;
        }
    )");
    return card;
}

QWidget *DashboardPage::buildAttendanceChart()
{
    auto *card = new QFrame(this);
    card->setObjectName("chartCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(14);

    auto *titleRow = new QHBoxLayout();
    auto *title = new QLabel("Weekly Attendance Overview", card);
    title->setObjectName("chartTitle");
    titleRow->addWidget(title);
    titleRow->addStretch();

    // Legend
    auto *leg1 = new QLabel("● Present", card);
    leg1->setStyleSheet("color:#2563EB; font-size:11px;");
    auto *leg2 = new QLabel("● Absent", card);
    leg2->setStyleSheet("color:#EF4444; font-size:11px;");
    auto *leg3 = new QLabel("● Late", card);
    leg3->setStyleSheet("color:#F59E0B; font-size:11px;");
    titleRow->addWidget(leg1);
    titleRow->addSpacing(8);
    titleRow->addWidget(leg2);
    titleRow->addSpacing(8);
    titleRow->addWidget(leg3);
    layout->addLayout(titleRow);

    // Bar chart using QFrames
    QStringList days = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    QVector<int> present = {420, 410, 435, 390, 445, 180};
    QVector<int> absent  = {32,  42,  17,  62,  7,   20};
    QVector<int> late    = {60,  55,  68,  45,  52,  15};

    auto *chartArea = new QWidget(card);
    chartArea->setFixedHeight(120);
    auto *chartLayout = new QHBoxLayout(chartArea);
    chartLayout->setContentsMargins(0, 0, 0, 0);
    chartLayout->setSpacing(8);

    int maxVal = 452;
    for (int i = 0; i < days.size(); i++) {
        auto *col = new QVBoxLayout();
        col->setSpacing(2);
        col->setAlignment(Qt::AlignBottom);

        // Stacked bar
        auto *barContainer = new QWidget(chartArea);
        barContainer->setFixedWidth(48);
        auto *barLayout = new QVBoxLayout(barContainer);
        barLayout->setContentsMargins(0, 0, 0, 0);
        barLayout->setSpacing(1);
        barLayout->setAlignment(Qt::AlignBottom);

        auto makeBar = [&](int val, const QString &color) {
            auto *b = new QFrame(barContainer);
            int h = qMax(2, (int)(val * 90.0 / maxVal));
            b->setFixedHeight(h);
            b->setStyleSheet(QString("background:%1; border-radius:3px;").arg(color));
            return b;
        };

        barLayout->addStretch();
        barLayout->addWidget(makeBar(late[i],    "#F59E0B"));
        barLayout->addWidget(makeBar(absent[i],  "#EF4444"));
        barLayout->addWidget(makeBar(present[i], "#2563EB"));

        auto *dayLbl = new QLabel(days[i], chartArea);
        dayLbl->setAlignment(Qt::AlignCenter);
        dayLbl->setStyleSheet("font-size:10px; color:#94A3B8;");

        col->addWidget(barContainer, 0, Qt::AlignHCenter);
        col->addWidget(dayLbl);
        chartLayout->addLayout(col);
    }

    layout->addWidget(chartArea);

    card->setStyleSheet(R"(
        QFrame#chartCard {
            background: #FFFFFF;
            border: 1px solid #E8ECF2;
            border-radius: 12px;
        }
        QLabel#chartTitle {
            font-size: 14px;
            font-weight: bold;
            color: #1E293B;
        }
    )");
    return card;
}
