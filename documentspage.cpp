#include "documentspage.h"
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>

DocumentsPage::DocumentsPage(QWidget *parent) : QWidget(parent)
{
    m_docs = {
        {"📄","Employee Handbook 2026",     "Policy",    "2.4 MB","HR Admin",      "Jan 15, 2026","Active"},
        {"📊","Q4 2025 Payroll Report",     "Finance",   "1.8 MB","Finance Team",  "Jan 10, 2026","Active"},
        {"📋","Attendance Policy",          "Policy",    "0.5 MB","HR Admin",      "Dec 20, 2025","Active"},
        {"📝","Offer Letter Template",      "Templates", "0.2 MB","HR Admin",      "Dec 15, 2025","Active"},
        {"📊","Annual Performance Report",  "Reports",   "3.1 MB","Management",    "Dec 01, 2025","Active"},
        {"📄","NDA Agreement Template",     "Legal",     "0.3 MB","Legal Team",    "Nov 25, 2025","Active"},
        {"📋","Leave Policy 2026",          "Policy",    "0.4 MB","HR Admin",      "Jan 20, 2026","Active"},
        {"📊","Q3 2025 HR Analytics",       "Reports",   "2.7 MB","HR Admin",      "Oct 15, 2025","Archived"},
        {"📝","Onboarding Checklist",       "Templates", "0.6 MB","HR Admin",      "Nov 10, 2025","Active"},
        {"📄","Code of Conduct",            "Policy",    "1.1 MB","HR Admin",      "Sep 01, 2025","Active"},
    };
    setupUi();
    populateTable();
}

void DocumentsPage::setupUi()
{
    setObjectName("docsPage");
    setStyleSheet("QWidget#docsPage{background:#F8FAFC;}");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32,28,32,28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Documents", this);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Manage and access company documents and files", this);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    auto *uploadBtn = new QPushButton("⬆  Upload Document", this);
    uploadBtn->setFixedHeight(40);
    uploadBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:8px;"
                             "padding:0 18px;font-size:13px;font-weight:bold;");
    uploadBtn->setCursor(Qt::PointingHandCursor);
    connect(uploadBtn, &QPushButton::clicked, this, &DocumentsPage::onUpload);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(uploadBtn);
    mainLayout->addLayout(headerRow);

    // ── Stats ──
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(14);

    struct DS { QString icon, label, value, bg; };
    QVector<DS> stats = {
        {"📁","Total Documents","10","#DBEAFE"},
        {"📄","Policies",       "4", "#DCFCE7"},
        {"📊","Reports",        "3", "#EDE9FE"},
        {"📝","Templates",      "2", "#FEF3C7"},
    };
    for (const auto &s : stats) {
        auto *card = new QFrame(this);
        auto *cl = new QHBoxLayout(card);
        cl->setContentsMargins(16,14,16,14);
        cl->setSpacing(12);
        auto *ic = new QLabel(s.icon, card);
        ic->setFixedSize(36,36);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QString("background:%1;border-radius:8px;font-size:18px;").arg(s.bg));
        auto *col = new QVBoxLayout();
        auto *vL = new QLabel(s.value, card); vL->setStyleSheet("font-size:20px;font-weight:bold;color:#1E293B;");
        auto *lL = new QLabel(s.label, card); lL->setStyleSheet("font-size:11px;color:#64748B;");
        col->addWidget(vL); col->addWidget(lL); col->setSpacing(1);
        cl->addWidget(ic);
        cl->addLayout(col);
        cl->addStretch();
        card->setStyleSheet("QFrame{background:white;border:1px solid #E8ECF2;border-radius:10px;}");
        statsRow->addWidget(card);
    }
    mainLayout->addLayout(statsRow);

    // ── Toolbar ──
    auto *toolRow = new QHBoxLayout();
    toolRow->setSpacing(10);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("🔍  Search documents...");
    m_searchEdit->setFixedHeight(40);
    m_searchEdit->setStyleSheet(
        "QLineEdit{border:1px solid #CBD5E0;border-radius:8px;padding:0 12px;"
        "font-size:13px;background:#FFFFFF;}"
        "QLineEdit:focus{border:2px solid #2563EB;}");
    connect(m_searchEdit, &QLineEdit::textChanged, this, &DocumentsPage::onSearch);

    m_catFilter = new QComboBox(this);
    m_catFilter->setFixedHeight(40);
    m_catFilter->addItems({"All Categories","Policy","Finance","Reports","Templates","Legal"});
    m_catFilter->setStyleSheet(
        "QComboBox{border:1px solid #CBD5E0;border-radius:8px;padding:0 10px;"
        "font-size:13px;background:#FFFFFF;min-width:150px;}"
        "QComboBox:focus{border:2px solid #2563EB;}");
    connect(m_catFilter, &QComboBox::currentTextChanged, this, &DocumentsPage::onFilterCategory);

    toolRow->addWidget(m_searchEdit, 1);
    toolRow->addWidget(m_catFilter);
    mainLayout->addLayout(toolRow);

    // ── Table ──
    m_table = new QTableWidget(this);
    m_table->setColumnCount(7);
    m_table->setHorizontalHeaderLabels({"Document","Category","Size","Uploaded By","Date","Status","Actions"});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->setColumnWidth(1,110); m_table->setColumnWidth(2,80);
    m_table->setColumnWidth(3,130); m_table->setColumnWidth(4,120);
    m_table->setColumnWidth(5,90);  m_table->setColumnWidth(6,120);
    m_table->verticalHeader()->setVisible(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setShowGrid(false);
    m_table->setFocusPolicy(Qt::NoFocus);
    m_table->setStyleSheet(R"(
        QTableWidget{background:white;border:1px solid #E8ECF2;border-radius:12px;
                     font-size:13px;color:#334155;}
        QHeaderView::section{background:#F8FAFC;border:none;border-bottom:1px solid #E8ECF2;
                             padding:10px 12px;font-size:12px;font-weight:bold;color:#64748B;}
        QTableWidget::item{padding:10px 12px;border-bottom:1px solid #F1F5F9;}
        QTableWidget::item:selected{background:#EEF2FF;color:#1E293B;}
    )");
    mainLayout->addWidget(m_table);
}

void DocumentsPage::populateTable()
{
    m_table->setRowCount(0);
    for (int i = 0; i < m_docs.size(); i++) {
        const auto &d = m_docs[i];
        m_table->insertRow(i);
        m_table->setRowHeight(i, 52);

        // Name cell
        auto *nw = new QWidget();
        auto *nl = new QHBoxLayout(nw);
        nl->setContentsMargins(8,4,8,4); nl->setSpacing(10);
        auto *ic = new QLabel(d.icon, nw);
        ic->setFixedSize(32,32);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet("background:#EEF2FF;border-radius:6px;font-size:16px;");
        auto *nameLbl = new QLabel(d.name, nw);
        nameLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
        nl->addWidget(ic); nl->addWidget(nameLbl); nl->addStretch();
        m_table->setCellWidget(i, 0, nw);

        // Category badge
        auto *cw = new QWidget();
        auto *cl = new QHBoxLayout(cw);
        cl->setContentsMargins(8,0,8,0);
        auto *catBadge = new QLabel(d.category, cw);
        catBadge->setAlignment(Qt::AlignCenter);
        catBadge->setFixedHeight(22);
        catBadge->setStyleSheet("background:#EEF2FF;color:#3730A3;border-radius:10px;"
                                "padding:0 10px;font-size:11px;font-weight:bold;");
        cl->addWidget(catBadge);
        m_table->setCellWidget(i, 1, cw);

        m_table->setItem(i, 2, new QTableWidgetItem(d.size));
        m_table->setItem(i, 3, new QTableWidgetItem(d.uploadedBy));
        m_table->setItem(i, 4, new QTableWidgetItem(d.date));

        // Status
        auto *sw = new QWidget();
        auto *sl = new QHBoxLayout(sw); sl->setContentsMargins(8,0,8,0);
        auto *sBadge = new QLabel(d.status, sw);
        sBadge->setAlignment(Qt::AlignCenter); sBadge->setFixedHeight(22);
        sBadge->setStyleSheet(d.status=="Active" ?
            "background:#DCFCE7;color:#166534;border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;" :
            "background:#F1F5F9;color:#64748B;border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        sl->addWidget(sBadge);
        m_table->setCellWidget(i, 5, sw);

        // Actions
        auto *aw = new QWidget();
        auto *al = new QHBoxLayout(aw); al->setContentsMargins(8,0,8,0); al->setSpacing(6);
        auto *viewBtn = new QPushButton("👁 View", aw);
        viewBtn->setStyleSheet("color:#2563EB;border:1px solid #BFDBFE;background:#EFF6FF;"
                               "border-radius:6px;padding:3px 8px;font-size:11px;");
        viewBtn->setCursor(Qt::PointingHandCursor);
        auto *dlBtn = new QPushButton("⬇", aw);
        dlBtn->setStyleSheet("color:#64748B;border:1px solid #CBD5E0;background:white;"
                             "border-radius:6px;padding:3px 8px;font-size:11px;");
        dlBtn->setCursor(Qt::PointingHandCursor);
        al->addWidget(viewBtn); al->addWidget(dlBtn); al->addStretch();
        m_table->setCellWidget(i, 6, aw);
    }
}

void DocumentsPage::onUpload()
{
    QString path = QFileDialog::getOpenFileName(this, "Select Document", "",
        "Documents (*.pdf *.doc *.docx *.xls *.xlsx *.ppt *.pptx *.txt)");
    if (!path.isEmpty()) {
        QFileInfo fi(path);
        m_docs.prepend({"📄", fi.fileName(), "General",
                         QString::number(fi.size()/1024.0/1024.0,'f',1)+" MB",
                         "John Doe", QDate::currentDate().toString("MMM d, yyyy"), "Active"});
        populateTable();
    }
}

void DocumentsPage::onSearch(const QString &text)
{
    applyFilter(text, m_catFilter->currentText());
}

void DocumentsPage::onFilterCategory(const QString &cat)
{
    applyFilter(m_searchEdit->text(), cat);
}

void DocumentsPage::applyFilter(const QString &search, const QString &cat)
{
    for (int i = 0; i < m_table->rowCount(); i++) {
        bool show = true;
        if (!search.isEmpty() &&
            !m_docs[i].name.contains(search, Qt::CaseInsensitive))
            show = false;
        if (cat != "All Categories" && m_docs[i].category != cat)
            show = false;
        m_table->setRowHidden(i, !show);
    }
}
