#include "attendancepage.h"
#include <QHeaderView>
#include <QDate>
#include <QScrollArea>
#include <QGridLayout>

AttendancePage::AttendancePage(QWidget *parent) : QWidget(parent)
{
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &AttendancePage::updateClock);
    m_timer->start(1000);
    setupUi();
}

void AttendancePage::setupUi()
{
    setObjectName("attendancePage");
    setStyleSheet("QWidget#attendancePage { background:#F8FAFC; }");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 28, 32, 28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Attendance Management", this);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Track employee attendance, shifts, and work hours", this);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    m_checkInBtn = new QPushButton("✅  Check In", this);
    m_checkInBtn->setFixedHeight(40);
    m_checkInBtn->setStyleSheet(
        "background:#16A34A;color:white;border:none;border-radius:8px;"
        "padding:0 18px;font-size:13px;font-weight:bold;");
    m_checkInBtn->setCursor(Qt::PointingHandCursor);
    connect(m_checkInBtn, &QPushButton::clicked, this, &AttendancePage::onCheckIn);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(m_checkInBtn);
    mainLayout->addLayout(headerRow);

    // ── Stat cards ──
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(14);
    struct SC { QString title, value, icon, color; };
    QVector<SC> stats = {
        {"Present Today",   "2",    "✅", "#DCFCE7"},
        {"Absent",          "1",    "❌", "#FEE2E2"},
        {"Late Arrivals",   "1",    "⚠", "#FEF3C7"},
        {"Attendance Rate", "60.0%","📈", "#DBEAFE"},
        {"Avg Work Hours",  "8.5h", "⏱", "#EDE9FE"},
    };
    for (const auto &s : stats)
        statsRow->addWidget(buildStatCard(s.title, s.value, s.icon, s.color));
    mainLayout->addLayout(statsRow);

    // ── Status banner ──
    m_statusBanner = new QFrame(this);
    m_statusBanner->setObjectName("statusBanner");
    m_statusBanner->setFixedHeight(90);
    auto *bannerLayout = new QHBoxLayout(m_statusBanner);
    bannerLayout->setContentsMargins(28, 0, 28, 0);

    auto *bannerLeft = new QVBoxLayout();
    bannerLeft->setSpacing(4);
    auto *bannerTop = new QLabel("Your Status Today", m_statusBanner);
    bannerTop->setStyleSheet("color:rgba(255,255,255,0.8);font-size:12px;");
    m_statusTitle = new QLabel("Not Checked In", m_statusBanner);
    m_statusTitle->setStyleSheet("color:white;font-size:20px;font-weight:bold;");
    m_statusDetail = new QLabel("Click 'Check In' to start your work day", m_statusBanner);
    m_statusDetail->setStyleSheet("color:rgba(255,255,255,0.7);font-size:12px;");
    bannerLeft->addWidget(bannerTop);
    bannerLeft->addWidget(m_statusTitle);
    bannerLeft->addWidget(m_statusDetail);

    m_clockLabel = new QLabel(QTime::currentTime().toString("hh:mm AP"), m_statusBanner);
    m_clockLabel->setStyleSheet("color:white;font-size:32px;font-weight:bold;");

    bannerLayout->addLayout(bannerLeft);
    bannerLayout->addStretch();
    bannerLayout->addWidget(m_clockLabel);

    m_statusBanner->setStyleSheet(
        "QFrame#statusBanner { background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 #6D28D9, stop:1 #4F46E5); border-radius:12px; }");
    mainLayout->addWidget(m_statusBanner);

    // ── Tabs ──
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->setStyleSheet(R"(
        QTabWidget::pane { border:1px solid #E8ECF2; border-radius:12px; background:white; }
        QTabBar::tab { padding:10px 20px; font-size:13px; color:#64748B;
                       border:1px solid #E8ECF2; background:#F8FAFC;
                       border-bottom:none; border-radius:8px 8px 0 0; }
        QTabBar::tab:selected { background:white; color:#2563EB; font-weight:bold;
                                border-bottom:2px solid white; }
    )");

    auto *todayTab = new QWidget(); setupTodayTab(todayTab);
    auto *shiftTab = new QWidget(); setupShiftTab(shiftTab);

    m_tabWidget->addTab(todayTab, "Today's Attendance");
    m_tabWidget->addTab(shiftTab, "Shift Management");

    mainLayout->addWidget(m_tabWidget);
}

QWidget *AttendancePage::buildStatCard(const QString &title, const QString &value,
                                       const QString &icon, const QString &color)
{
    auto *card = new QFrame(this);
    card->setObjectName("attStatCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(4);

    auto *topRow = new QHBoxLayout();
    auto *valLbl = new QLabel(value, card);
    valLbl->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *ic = new QLabel(icon, card);
    ic->setFixedSize(32,32);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QString("background:%1;border-radius:6px;font-size:16px;").arg(color));
    topRow->addWidget(valLbl);
    topRow->addStretch();
    topRow->addWidget(ic);

    auto *titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet("font-size:11px;color:#64748B;");

    layout->addLayout(topRow);
    layout->addWidget(titleLbl);
    card->setStyleSheet("QFrame#attStatCard{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
    return card;
}

void AttendancePage::setupTodayTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(12);

    auto *headerRow = new QHBoxLayout();
    auto *title = new QLabel(QString("Today's Attendance\n%1")
        .arg(QDate::currentDate().toString("dddd, MMMM d, yyyy")), tab);
    title->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");

    auto *exportBtn = new QPushButton("⬇  Export", tab);
    exportBtn->setStyleSheet("border:1px solid #CBD5E0;border-radius:7px;padding:6px 14px;font-size:12px;background:white;");
    headerRow->addWidget(title);
    headerRow->addStretch();
    headerRow->addWidget(exportBtn);
    layout->addLayout(headerRow);

    m_attendanceTable = new QTableWidget(tab);
    m_attendanceTable->setColumnCount(7);
    m_attendanceTable->setHorizontalHeaderLabels(
        {"Employee","Designation","Check In","Check Out","Work Hours","Location","Status"});
    m_attendanceTable->horizontalHeader()->setStretchLastSection(false);
    m_attendanceTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_attendanceTable->verticalHeader()->setVisible(false);
    m_attendanceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_attendanceTable->setShowGrid(false);
    m_attendanceTable->setAlternatingRowColors(false);
    m_attendanceTable->setFocusPolicy(Qt::NoFocus);
    m_attendanceTable->setStyleSheet(R"(
        QTableWidget { border:none; font-size:12px; color:#334155; background:white; }
        QHeaderView::section { background:#F8FAFC; border:none; border-bottom:1px solid #E8ECF2;
                               padding:8px; font-size:11px; font-weight:bold; color:#64748B; }
        QTableWidget::item { padding:10px 8px; border-bottom:1px solid #F1F5F9; }
        QTableWidget::item:selected { background:#EEF2FF; color:#1E293B; }
    )");

    struct AttRecord { QString name, empId, designation, checkIn, checkOut, hours, location, status; };
    QVector<AttRecord> records = {
        {"Jane Smith",   "EMP001","Senior Full Stack Developer","09:15 AM","06:30 PM","9h 15m","Office","Present"},
        {"Michael Chen", "EMP002","DevOps Engineer",            "08:45 AM","05:45 PM","9h 0m", "Remote","Present"},
        {"Sarah Wilson", "EMP003","Engineering Manager",        "10:30 AM","—",       "—",     "Office","Late"},
        {"David Brown",  "EMP004","Product Manager",            "—",       "—",       "—",     "—",     "Absent"},
        {"Emma Davis",   "EMP005","UI/UX Designer",             "09:00 AM","06:00 PM","9h 0m", "Remote","Present"},
    };

    m_attendanceTable->setRowCount(records.size());
    for (int i = 0; i < records.size(); i++) {
        m_attendanceTable->setRowHeight(i, 52);
        const auto &r = records[i];

        // Name cell
        auto *nameWidget = new QWidget();
        auto *nLayout = new QVBoxLayout(nameWidget);
        nLayout->setContentsMargins(4, 2, 4, 2);
        nLayout->setSpacing(1);
        auto *nLbl = new QLabel(r.name, nameWidget);
        nLbl->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
        auto *idLbl = new QLabel(r.empId, nameWidget);
        idLbl->setStyleSheet("font-size:10px;color:#94A3B8;");
        nLayout->addWidget(nLbl);
        nLayout->addWidget(idLbl);
        m_attendanceTable->setCellWidget(i, 0, nameWidget);

        m_attendanceTable->setItem(i, 1, new QTableWidgetItem(r.designation));
        m_attendanceTable->setItem(i, 2, new QTableWidgetItem("→ " + r.checkIn));
        m_attendanceTable->setItem(i, 3, new QTableWidgetItem("← " + r.checkOut));
        m_attendanceTable->setItem(i, 4, new QTableWidgetItem(r.hours));
        m_attendanceTable->setItem(i, 5, new QTableWidgetItem(r.location));

        // Status badge
        auto *sw = new QWidget();
        auto *sl = new QHBoxLayout(sw);
        sl->setContentsMargins(4, 0, 4, 0);
        auto *badge = new QLabel(r.status, sw);
        badge->setAlignment(Qt::AlignCenter);
        badge->setFixedHeight(22);
        QString badgeStyle;
        if      (r.status == "Present") badgeStyle = "background:#DCFCE7;color:#166534;";
        else if (r.status == "Absent")  badgeStyle = "background:#FEE2E2;color:#991B1B;";
        else                            badgeStyle = "background:#FEF3C7;color:#92400E;";
        badge->setStyleSheet(badgeStyle + "border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        sl->addWidget(badge);
        m_attendanceTable->setCellWidget(i, 6, sw);
    }

    layout->addWidget(m_attendanceTable);
}

void AttendancePage::setupShiftTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(14);

    auto *title = new QLabel("Shift Schedules", tab);
    title->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    auto *sub = new QLabel("Manage work shifts and schedules", tab);
    sub->setStyleSheet("font-size:12px;color:#94A3B8;");
    layout->addWidget(title);
    layout->addWidget(sub);

    auto *shiftRow = new QHBoxLayout();
    shiftRow->setSpacing(14);

    struct Shift { QString name, icon, timing, empCount, iconColor; };
    QVector<Shift> shifts = {
        {"Day Shift",       "☀",  "09:00 AM - 06:00 PM", "45", "#FEF3C7"},
        {"Night Shift",     "🌙",  "09:00 PM - 06:00 AM", "8",  "#EDE9FE"},
        {"Flexible Hours",  "⏱",  "Flexible - Flexible",  "12", "#DCFCE7"},
    };

    for (const auto &s : shifts) {
        auto *card = new QFrame(tab);
        card->setObjectName("shiftCard");
        auto *cl = new QVBoxLayout(card);
        cl->setContentsMargins(20, 18, 20, 18);
        cl->setSpacing(12);

        auto *topRow = new QHBoxLayout();
        auto *nameLbl = new QLabel(s.name, card);
        nameLbl->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
        auto *icLbl = new QLabel(s.icon, card);
        icLbl->setFixedSize(32,32);
        icLbl->setAlignment(Qt::AlignCenter);
        icLbl->setStyleSheet(QString("background:%1;border-radius:6px;font-size:18px;").arg(s.iconColor));
        topRow->addWidget(nameLbl);
        topRow->addStretch();
        topRow->addWidget(icLbl);
        cl->addLayout(topRow);

        auto *timingLbl = new QLabel("Timing\n" + s.timing, card);
        timingLbl->setStyleSheet("font-size:12px;color:#64748B;line-height:1.6;");
        cl->addWidget(timingLbl);

        auto *empLbl = new QLabel("Employees", card);
        empLbl->setStyleSheet("font-size:11px;color:#64748B;");
        auto *empCount = new QLabel(s.empCount, card);
        empCount->setStyleSheet("font-size:24px;font-weight:bold;color:#2563EB;");
        cl->addWidget(empLbl);
        cl->addWidget(empCount);

        card->setStyleSheet("QFrame#shiftCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
        shiftRow->addWidget(card);
    }
    layout->addLayout(shiftRow);
    layout->addStretch();
}

void AttendancePage::onCheckIn()
{
    m_checkedIn = true;
    m_checkInTime = QTime::currentTime();
    m_statusTitle->setText("✅  Checked In");
    m_statusDetail->setText(QString("Check-in: %1 • Work Hours: 0h 0m")
        .arg(m_checkInTime.toString("hh:mm AP")));
    m_checkInBtn->setText("⬛  Check Out");
    m_checkInBtn->setStyleSheet(
        "background:#DC2626;color:white;border:none;border-radius:8px;"
        "padding:0 18px;font-size:13px;font-weight:bold;");
    disconnect(m_checkInBtn, &QPushButton::clicked, this, &AttendancePage::onCheckIn);
    connect(m_checkInBtn, &QPushButton::clicked, this, &AttendancePage::onCheckOut);
}

void AttendancePage::onCheckOut()
{
    m_checkedIn = false;
    QTime now = QTime::currentTime();
    int secs = m_checkInTime.secsTo(now);
    int hrs  = secs / 3600, mins = (secs % 3600) / 60;
    m_statusTitle->setText("⬛  Checked Out");
    m_statusDetail->setText(QString("Total work time: %1h %2m").arg(hrs).arg(mins));
    m_checkInBtn->setText("✅  Check In");
    m_checkInBtn->setStyleSheet(
        "background:#16A34A;color:white;border:none;border-radius:8px;"
        "padding:0 18px;font-size:13px;font-weight:bold;");
    disconnect(m_checkInBtn, &QPushButton::clicked, this, &AttendancePage::onCheckOut);
    connect(m_checkInBtn, &QPushButton::clicked, this, &AttendancePage::onCheckIn);
}

void AttendancePage::updateClock()
{
    m_clockLabel->setText(QTime::currentTime().toString("hh:mm AP"));
    if (m_checkedIn) {
        int secs = m_checkInTime.secsTo(QTime::currentTime());
        int hrs  = secs / 3600, mins = (secs % 3600) / 60;
        m_statusDetail->setText(QString("Check-in: %1 • Work Hours: %2h %3m")
            .arg(m_checkInTime.toString("hh:mm AP")).arg(hrs).arg(mins));
    }
}

void AttendancePage::onTabChanged(int) {}
