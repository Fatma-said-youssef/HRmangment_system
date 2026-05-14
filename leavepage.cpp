#include "leavepage.h"
#include <QHeaderView>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDate>

// ── ApplyLeaveDialog ──────────────────────────────────────────────────────────
ApplyLeaveDialog::ApplyLeaveDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Apply for Leave");
    setFixedWidth(440);
    setModal(true);
    setStyleSheet("QDialog{background:#FFFFFF;}");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(28,24,28,24);
    layout->setSpacing(16);

    auto *title = new QLabel("Apply for Leave", this);
    title->setStyleSheet("font-size:16px;font-weight:bold;color:#1E293B;");
    layout->addWidget(title);

    QString fieldStyle = "border:1px solid #CBD5E0;border-radius:7px;padding:6px 10px;"
                         "font-size:13px;background:#F7FAFC;";

    auto *form = new QFormLayout();
    form->setSpacing(12);

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({"Annual Leave","Sick Leave","Casual Leave","Maternity Leave",
                           "Paternity Leave","Unpaid Leave"});
    m_typeCombo->setStyleSheet(fieldStyle);

    m_startDate = new QDateEdit(QDate::currentDate(), this);
    m_startDate->setCalendarPopup(true);
    m_startDate->setDisplayFormat("MM/dd/yyyy");
    m_startDate->setStyleSheet(fieldStyle);

    m_endDate = new QDateEdit(QDate::currentDate().addDays(1), this);
    m_endDate->setCalendarPopup(true);
    m_endDate->setDisplayFormat("MM/dd/yyyy");
    m_endDate->setStyleSheet(fieldStyle);

    m_reasonEdit = new QTextEdit(this);
    m_reasonEdit->setPlaceholderText("Reason for leave...");
    m_reasonEdit->setFixedHeight(80);
    m_reasonEdit->setStyleSheet(fieldStyle);

    QString lbl = "QLabel{font-size:12px;font-weight:bold;color:#374151;}";
    auto addRow = [&](const QString &l, QWidget *w){
        auto *lb = new QLabel(l,this); lb->setStyleSheet(lbl);
        form->addRow(lb, w);
    };
    addRow("Leave Type",  m_typeCombo);
    addRow("Start Date",  m_startDate);
    addRow("End Date",    m_endDate);
    addRow("Reason",      m_reasonEdit);
    layout->addLayout(form);

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
    btns->button(QDialogButtonBox::Ok)->setText("Submit Request");
    btns->button(QDialogButtonBox::Ok)->setStyleSheet(
        "background:#2563EB;color:white;border:none;border-radius:7px;padding:8px 18px;font-weight:bold;");
    btns->button(QDialogButtonBox::Cancel)->setStyleSheet(
        "border:1px solid #CBD5E0;border-radius:7px;padding:8px 18px;");
    connect(btns,&QDialogButtonBox::accepted,this,&QDialog::accept);
    connect(btns,&QDialogButtonBox::rejected,this,&QDialog::reject);
    layout->addWidget(btns);
}

ApplyLeaveDialog::LeaveData ApplyLeaveDialog::data() const
{
    int days = m_startDate->date().daysTo(m_endDate->date()) + 1;
    return { m_typeCombo->currentText(),
             m_startDate->date().toString("M/d/yyyy"),
             m_endDate->date().toString("M/d/yyyy"),
             m_reasonEdit->toPlainText(), days };
}

// ── LeavePage ─────────────────────────────────────────────────────────────────
LeavePage::LeavePage(QWidget *parent) : QWidget(parent)
{
    m_requests = {
        {"LR-001","Jane Smith",   "Engineering","Annual Leave","2/12/2026","2/16/2026",5,"pending"},
        {"LR-002","Michael Chen", "Engineering","Sick Leave",  "2/8/2026", "2/8/2026", 1,"approved"},
        {"LR-003","Sarah Wilson", "Sales",      "Annual Leave","3/10/2026","3/14/2026",5,"approved"},
        {"LR-004","David Brown",  "Marketing",  "Casual Leave","2/15/2026","2/15/2026",1,"pending"},
        {"LR-005","Emma Davis",   "Product",    "Annual Leave","2/18/2026","2/19/2026",2,"rejected"},
    };
    setupUi();
}

void LeavePage::setupUi()
{
    setObjectName("leavePage");
    setStyleSheet("QWidget#leavePage{background:#F8FAFC;}");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32,28,32,28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Time Off & Leave Management", this);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Manage employee leave requests and track leave balances", this);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    auto *applyBtn = new QPushButton("➕  Apply for Leave", this);
    applyBtn->setFixedHeight(40);
    applyBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:8px;"
                            "padding:0 18px;font-size:13px;font-weight:bold;");
    applyBtn->setCursor(Qt::PointingHandCursor);
    connect(applyBtn, &QPushButton::clicked, this, &LeavePage::onApplyLeave);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(applyBtn);
    mainLayout->addLayout(headerRow);

    // ── Stat cards ──
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(14);
    statsRow->addWidget(buildStatCard("Pending Requests",   "2","awaiting approval","#FEF3C7"));
    statsRow->addWidget(buildStatCard("Approved This Month","2","leave requests",   "#DCFCE7"));
    statsRow->addWidget(buildStatCard("Total Days",         "14","days requested",  "#DBEAFE"));
    statsRow->addWidget(buildStatCard("Avg Processing Time","2.5 hrs","to approve/reject","#EDE9FE"));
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

    auto *reqTab = new QWidget(); setupRequestsTab(reqTab);
    auto *balTab = new QWidget(); setupBalanceTab(balTab);

    tabWidget->addTab(reqTab, "Leave Requests");
    tabWidget->addTab(balTab, "Leave Balances");
    mainLayout->addWidget(tabWidget);
}

QWidget *LeavePage::buildStatCard(const QString &title, const QString &value,
                                   const QString &sub, const QString &color)
{
    auto *card = new QFrame(this);
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(16,14,16,14);
    layout->setSpacing(2);

    auto *topRow = new QHBoxLayout();
    auto *valLbl = new QLabel(value, card);
    valLbl->setStyleSheet("font-size:24px;font-weight:bold;color:#1E293B;");
    auto *ic = new QLabel("📋", card);
    ic->setFixedSize(28,28);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QString("background:%1;border-radius:6px;").arg(color));
    topRow->addWidget(valLbl);
    topRow->addStretch();
    topRow->addWidget(ic);

    auto *tLbl = new QLabel(title, card);
    tLbl->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
    auto *sLbl = new QLabel(sub, card);
    sLbl->setStyleSheet("font-size:10px;color:#94A3B8;");

    layout->addLayout(topRow);
    layout->addWidget(tLbl);
    layout->addWidget(sLbl);
    card->setStyleSheet("QFrame{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
    return card;
}

void LeavePage::setupRequestsTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20,16,20,16);
    layout->setSpacing(12);

    auto *toolRow = new QHBoxLayout();
    auto *title = new QLabel("Leave Requests", tab);
    title->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    auto *searchEdit = new QLineEdit(tab);
    searchEdit->setPlaceholderText("🔍 Search requests...");
    searchEdit->setFixedHeight(36);
    searchEdit->setFixedWidth(200);
    searchEdit->setStyleSheet("border:1px solid #CBD5E0;border-radius:7px;padding:0 10px;font-size:12px;background:white;");
    auto *exportBtn = new QPushButton("⬇ Export", tab);
    exportBtn->setStyleSheet("border:1px solid #CBD5E0;border-radius:7px;padding:6px 14px;font-size:12px;background:white;");
    toolRow->addWidget(title);
    toolRow->addStretch();
    toolRow->addWidget(searchEdit);
    toolRow->addWidget(exportBtn);
    layout->addLayout(toolRow);

    m_requestsTable = new QTableWidget(tab);
    m_requestsTable->setColumnCount(8);
    m_requestsTable->setHorizontalHeaderLabels(
        {"Request ID","Employee","Leave Type","Start Date","End Date","Days","Status","Actions"});
    m_requestsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_requestsTable->verticalHeader()->setVisible(false);
    m_requestsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_requestsTable->setShowGrid(false);
    m_requestsTable->setFocusPolicy(Qt::NoFocus);
    m_requestsTable->setStyleSheet(R"(
        QTableWidget{border:none;font-size:12px;color:#334155;background:white;}
        QHeaderView::section{background:#F8FAFC;border:none;border-bottom:1px solid #E8ECF2;
                             padding:8px;font-size:11px;font-weight:bold;color:#64748B;}
        QTableWidget::item{padding:10px 8px;border-bottom:1px solid #F1F5F9;}
        QTableWidget::item:selected{background:#EEF2FF;color:#1E293B;}
    )");
    populateTable();
    layout->addWidget(m_requestsTable);
}

void LeavePage::populateTable()
{
    m_requestsTable->setRowCount(0);
    for (int i = 0; i < m_requests.size(); i++) {
        const auto &r = m_requests[i];
        m_requestsTable->insertRow(i);
        m_requestsTable->setRowHeight(i, 50);

        m_requestsTable->setItem(i, 0, new QTableWidgetItem(r.id));

        auto *empW = new QWidget();
        auto *el = new QVBoxLayout(empW);
        el->setContentsMargins(4,2,4,2); el->setSpacing(1);
        auto *nL = new QLabel(r.employee, empW);
        nL->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
        auto *dL = new QLabel(r.dept, empW);
        dL->setStyleSheet("font-size:10px;color:#94A3B8;");
        el->addWidget(nL); el->addWidget(dL);
        m_requestsTable->setCellWidget(i, 1, empW);

        m_requestsTable->setItem(i, 2, new QTableWidgetItem(r.leaveType));
        m_requestsTable->setItem(i, 3, new QTableWidgetItem(r.startDate));
        m_requestsTable->setItem(i, 4, new QTableWidgetItem(r.endDate));
        m_requestsTable->setItem(i, 5, new QTableWidgetItem(QString::number(r.days)));

        // Status badge
        auto *sw = new QWidget();
        auto *sl = new QHBoxLayout(sw);
        sl->setContentsMargins(4,0,4,0);
        auto *badge = new QLabel(r.status, sw);
        badge->setAlignment(Qt::AlignCenter);
        badge->setFixedHeight(22);
        QString bs;
        if      (r.status=="approved") bs="background:#DCFCE7;color:#166534;";
        else if (r.status=="rejected") bs="background:#FEE2E2;color:#991B1B;";
        else                            bs="background:#FEF3C7;color:#92400E;";
        badge->setStyleSheet(bs+"border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        sl->addWidget(badge);
        m_requestsTable->setCellWidget(i, 6, sw);

        // Actions
        auto *aw = new QWidget();
        auto *al = new QHBoxLayout(aw);
        al->setContentsMargins(4,0,4,0); al->setSpacing(6);

        if (r.status == "pending") {
            auto *approveBtn = new QPushButton("✅ Approve", aw);
            approveBtn->setStyleSheet("background:transparent;border:1px solid #16A34A;color:#16A34A;"
                                      "border-radius:6px;padding:3px 8px;font-size:11px;");
            approveBtn->setCursor(Qt::PointingHandCursor);
            int row = i;
            connect(approveBtn, &QPushButton::clicked, this, [this,row](){ onApprove(row); });

            auto *rejectBtn = new QPushButton("❌ Reject", aw);
            rejectBtn->setStyleSheet("background:transparent;border:1px solid #DC2626;color:#DC2626;"
                                     "border-radius:6px;padding:3px 8px;font-size:11px;");
            rejectBtn->setCursor(Qt::PointingHandCursor);
            connect(rejectBtn, &QPushButton::clicked, this, [this,row](){ onReject(row); });

            al->addWidget(approveBtn);
            al->addWidget(rejectBtn);
        } else {
            auto *viewBtn = new QPushButton("View Details", aw);
            viewBtn->setStyleSheet("color:#2563EB;border:none;background:transparent;font-size:12px;font-weight:bold;");
            al->addWidget(viewBtn);
        }
        m_requestsTable->setCellWidget(i, 7, aw);
    }
}

void LeavePage::setupBalanceTab(QWidget *tab)
{
    auto *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(20,16,20,16);
    layout->setSpacing(10);

    auto *title = new QLabel("Leave Balances — Current Year", tab);
    title->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");
    layout->addWidget(title);

    struct Balance { QString type, icon, total, used, remaining; };
    QVector<Balance> balances = {
        {"Annual Leave",   "✈","21","8","13"},
        {"Sick Leave",     "❤","10","2","8"},
        {"Casual Leave",   "☂","6", "1","5"},
        {"Maternity Leave","👶","90","0","90"},
    };

    auto *grid = new QGridLayout();
    grid->setSpacing(14);
    int col = 0;
    for (const auto &b : balances) {
        auto *card = new QFrame(tab);
        auto *cl = new QVBoxLayout(card);
        cl->setContentsMargins(18,16,18,16);
        cl->setSpacing(8);

        auto *hRow = new QHBoxLayout();
        auto *icLbl = new QLabel(b.icon, card);
        icLbl->setStyleSheet("font-size:20px;");
        auto *tLbl = new QLabel(b.type, card);
        tLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
        hRow->addWidget(icLbl);
        hRow->addWidget(tLbl);
        hRow->addStretch();
        cl->addLayout(hRow);

        auto *statsRow = new QHBoxLayout();
        auto addStat = [&](const QString &val, const QString &lbl, const QString &color){
            auto *vl = new QVBoxLayout();
            auto *v = new QLabel(val, card);
            v->setStyleSheet(QString("font-size:20px;font-weight:bold;color:%1;").arg(color));
            auto *l = new QLabel(lbl, card);
            l->setStyleSheet("font-size:10px;color:#94A3B8;");
            vl->addWidget(v); vl->addWidget(l);
            statsRow->addLayout(vl);
        };
        addStat(b.total,     "Total",     "#1E293B");
        statsRow->addSpacing(16);
        addStat(b.used,      "Used",      "#EF4444");
        statsRow->addSpacing(16);
        addStat(b.remaining, "Remaining", "#16A34A");
        cl->addLayout(statsRow);

        // Progress bar
        int pct = b.total.toInt() > 0 ?
                      (int)(b.used.toInt() * 100.0 / b.total.toInt()) : 0;
        auto *barBg = new QFrame(card);
        barBg->setFixedHeight(6);
        barBg->setStyleSheet("background:#E8ECF2;border-radius:3px;");
        auto *barFill = new QFrame(barBg);
        barFill->setFixedHeight(6);
        barFill->setFixedWidth(qMax(4, pct * 180 / 100));
        barFill->setStyleSheet("background:#2563EB;border-radius:3px;");
        cl->addWidget(barBg);

        card->setStyleSheet("QFrame{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
        grid->addWidget(card, 0, col++);
    }
    layout->addLayout(grid);
    layout->addStretch();
}

void LeavePage::onApplyLeave()
{
    ApplyLeaveDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        auto d = dlg.data();
        m_requests.prepend({QString("LR-%1").arg(m_requests.size()+1, 3, 10, QChar('0')),
                            "John Doe", "Engineering", d.leaveType,
                            d.startDate, d.endDate, d.days, "pending"});
        populateTable();
    }
}

void LeavePage::onApprove(int row)
{
    if (row >= 0 && row < m_requests.size()) {
        m_requests[row].status = "approved";
        populateTable();
    }
}

void LeavePage::onReject(int row)
{
    if (row >= 0 && row < m_requests.size()) {
        m_requests[row].status = "rejected";
        populateTable();
    }
}
