#include "employeespage.h"
#include <QHeaderView>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QScrollArea>

// ── AddEmployeeDialog ─────────────────────────────────────────────────────────
AddEmployeeDialog::AddEmployeeDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Add New Employee");
    setFixedWidth(480);
    setModal(true);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(16);

    auto *title = new QLabel("Add New Employee", this);
    title->setStyleSheet("font-size:16px; font-weight:bold; color:#1E293B;");
    layout->addWidget(title);

    auto *form = new QFormLayout();
    form->setSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft);

    m_nameEdit     = new QLineEdit(this); m_nameEdit->setPlaceholderText("Full name");
    m_emailEdit    = new QLineEdit(this); m_emailEdit->setPlaceholderText("email@company.com");
    m_phoneEdit    = new QLineEdit(this); m_phoneEdit->setPlaceholderText("+1 (555) 000-0000");
    m_positionEdit = new QLineEdit(this); m_positionEdit->setPlaceholderText("Job title");
    m_locationEdit = new QLineEdit(this); m_locationEdit->setPlaceholderText("City");

    m_deptCombo = new QComboBox(this);
    m_deptCombo->addItems({"Engineering","Sales","Marketing","Product","HR","Finance"});

    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItems({"Active","Onboarding","Inactive"});

    QString fieldStyle = "QLineEdit,QComboBox { border:1px solid #CBD5E0; border-radius:7px; "
                         "padding:6px 10px; font-size:13px; background:#F7FAFC; }"
                         "QLineEdit:focus,QComboBox:focus { border:2px solid #2563EB; background:white; }";

    for (auto *w : {m_nameEdit,m_emailEdit,m_phoneEdit,m_positionEdit,m_locationEdit})
        w->setStyleSheet(fieldStyle);
    m_deptCombo->setStyleSheet(fieldStyle);
    m_statusCombo->setStyleSheet(fieldStyle);

    QString lbl = "QLabel{font-size:12px;font-weight:bold;color:#374151;}";
    auto addRow = [&](const QString &l, QWidget *w){
        auto *lb = new QLabel(l, this); lb->setStyleSheet(lbl);
        form->addRow(lb, w);
    };
    addRow("Full Name",   m_nameEdit);
    addRow("Email",       m_emailEdit);
    addRow("Phone",       m_phoneEdit);
    addRow("Department",  m_deptCombo);
    addRow("Position",    m_positionEdit);
    addRow("Location",    m_locationEdit);
    addRow("Status",      m_statusCombo);

    layout->addLayout(form);

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btns->button(QDialogButtonBox::Ok)->setText("Add Employee");
    btns->button(QDialogButtonBox::Ok)->setStyleSheet(
        "background:#2563EB;color:white;border:none;border-radius:7px;padding:8px 18px;font-weight:bold;");
    btns->button(QDialogButtonBox::Cancel)->setStyleSheet(
        "border:1px solid #CBD5E0;border-radius:7px;padding:8px 18px;");
    connect(btns, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(btns);

    setStyleSheet("QDialog { background:#FFFFFF; }");
}

AddEmployeeDialog::EmployeeData AddEmployeeDialog::data() const
{
    return { m_nameEdit->text(), m_deptCombo->currentText(),
             m_positionEdit->text(), m_locationEdit->text(),
             m_emailEdit->text(), m_phoneEdit->text(),
             m_statusCombo->currentText() };
}

// ── EmployeesPage ─────────────────────────────────────────────────────────────
EmployeesPage::EmployeesPage(QWidget *parent) : QWidget(parent)
{
    m_employees = {
        {"JS","Jane Smith",   "EMP001","Engineering","Senior Frontend Engineer","San Francisco","Active","#1E40AF"},
        {"MC","Michael Chen", "EMP002","Engineering","Backend Engineer",        "Austin",        "Active","#065F46"},
        {"SW","Sarah Wilson", "EMP003","Sales",       "Sales Director",          "New York",      "Active","#92400E"},
        {"DB","David Brown",  "EMP004","Marketing",   "Marketing Manager",       "Chicago",       "Active","#5B21B6"},
        {"ED","Emma Davis",   "EMP005","Product",     "Product Manager",         "San Francisco", "Onboarding","#991B1B"},
        {"RK","Rahul Kumar",  "EMP006","Engineering", "DevOps Engineer",         "Austin",        "Active","#1E40AF"},
        {"LM","Lisa Morgan",  "EMP007","HR",          "HR Specialist",           "New York",      "Active","#065F46"},
        {"AT","Alex Turner",  "EMP008","Finance",     "Financial Analyst",       "Chicago",       "Active","#92400E"},
    };
    setupUi();
    populateTable();
}

void EmployeesPage::setupUi()
{
    setObjectName("empPage");
    setStyleSheet("QWidget#empPage { background: #F8FAFC; }");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 28, 32, 28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("Employee Directory", this);
    pageTitle->setStyleSheet("font-size:22px; font-weight:bold; color:#1E293B;");
    auto *pageSub   = new QLabel("Manage and view all employee records", this);
    pageSub->setStyleSheet("font-size:12px; color:#94A3B8;");
    titleCol->addWidget(pageTitle);
    titleCol->addWidget(pageSub);
    titleCol->setSpacing(2);

    m_addBtn = new QPushButton("➕  Add Employee", this);
    m_addBtn->setObjectName("primaryBtn");
    m_addBtn->setFixedHeight(40);
    m_addBtn->setCursor(Qt::PointingHandCursor);
    m_addBtn->setStyleSheet(
        "QPushButton#primaryBtn{background:#2563EB;color:white;border:none;"
        "border-radius:8px;padding:0 18px;font-size:13px;font-weight:bold;}"
        "QPushButton#primaryBtn:hover{background:#1D4ED8;}");
    connect(m_addBtn, &QPushButton::clicked, this, &EmployeesPage::onAddEmployee);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(m_addBtn);
    mainLayout->addLayout(headerRow);

    // ── Toolbar ──
    auto *toolRow = new QHBoxLayout();
    toolRow->setSpacing(10);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("🔍  Search by name, email, department...");
    m_searchEdit->setFixedHeight(40);
    m_searchEdit->setStyleSheet(
        "QLineEdit{border:1px solid #CBD5E0;border-radius:8px;padding:0 12px;"
        "font-size:13px;background:#FFFFFF;}"
        "QLineEdit:focus{border:2px solid #2563EB;}");
    connect(m_searchEdit, &QLineEdit::textChanged, this, &EmployeesPage::onSearch);

    m_deptFilter = new QComboBox(this);
    m_deptFilter->setFixedHeight(40);
    m_deptFilter->addItems({"All Departments","Engineering","Sales","Marketing","Product","HR","Finance"});
    m_deptFilter->setStyleSheet(
        "QComboBox{border:1px solid #CBD5E0;border-radius:8px;padding:0 10px;"
        "font-size:13px;background:#FFFFFF;min-width:160px;}"
        "QComboBox:focus{border:2px solid #2563EB;}");
    connect(m_deptFilter, &QComboBox::currentTextChanged, this, &EmployeesPage::onFilterDept);

    auto *exportBtn = new QPushButton("⬇  Export", this);
    exportBtn->setFixedHeight(40);
    exportBtn->setStyleSheet("border:1px solid #CBD5E0;border-radius:8px;padding:0 14px;font-size:13px;background:white;");

    m_countLabel = new QLabel(this);
    m_countLabel->setStyleSheet("font-size:12px; color:#64748B;");

    toolRow->addWidget(m_searchEdit, 1);
    toolRow->addWidget(m_deptFilter);
    toolRow->addWidget(exportBtn);
    toolRow->addStretch();
    toolRow->addWidget(m_countLabel);
    mainLayout->addLayout(toolRow);

    // ── Table ──
    m_table = new QTableWidget(this);
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({"Employee","Department","Position","Location","Status","Actions"});
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_table->setColumnWidth(0, 220);
    m_table->setColumnWidth(1, 130);
    m_table->setColumnWidth(3, 130);
    m_table->setColumnWidth(4, 110);
    m_table->setColumnWidth(5, 110);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(false);
    m_table->setShowGrid(false);
    m_table->setFocusPolicy(Qt::NoFocus);
    m_table->setStyleSheet(R"(
        QTableWidget {
            background: #FFFFFF;
            border: 1px solid #E8ECF2;
            border-radius: 12px;
            font-size: 13px;
            color: #334155;
        }
        QHeaderView::section {
            background: #F8FAFC;
            border: none;
            border-bottom: 1px solid #E8ECF2;
            padding: 10px 12px;
            font-size: 12px;
            font-weight: bold;
            color: #64748B;
        }
        QTableWidget::item { padding: 10px 12px; border-bottom: 1px solid #F1F5F9; }
        QTableWidget::item:selected { background: #EEF2FF; color: #1E293B; }
    )");
    mainLayout->addWidget(m_table);
}

void EmployeesPage::populateTable()
{
    m_table->setRowCount(0);
    m_countLabel->setText(QString("Total: %1 employees").arg(m_employees.size()));

    for (int i = 0; i < m_employees.size(); i++) {
        const auto &e = m_employees[i];
        m_table->insertRow(i);
        m_table->setRowHeight(i, 56);

        // Employee cell (avatar + name + id)
        auto *empWidget = new QWidget();
        auto *empLayout = new QHBoxLayout(empWidget);
        empLayout->setContentsMargins(8, 4, 8, 4);
        empLayout->setSpacing(10);
        auto *avatar = new QLabel(e.initials, empWidget);
        avatar->setFixedSize(34, 34);
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setStyleSheet(QString("background:%1;border-radius:17px;color:white;"
                                      "font-size:12px;font-weight:bold;").arg(e.avatarColor));
        auto *nameCol = new QVBoxLayout();
        nameCol->setSpacing(1);
        auto *nameLbl = new QLabel(e.name, empWidget);
        nameLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
        auto *idLbl = new QLabel(e.empId, empWidget);
        idLbl->setStyleSheet("font-size:10px;color:#94A3B8;");
        nameCol->addWidget(nameLbl);
        nameCol->addWidget(idLbl);
        empLayout->addWidget(avatar);
        empLayout->addLayout(nameCol);
        empLayout->addStretch();
        m_table->setCellWidget(i, 0, empWidget);

        m_table->setItem(i, 1, new QTableWidgetItem(e.department));
        m_table->setItem(i, 2, new QTableWidgetItem(e.position));
        m_table->setItem(i, 3, new QTableWidgetItem("📍 " + e.location));

        // Status badge
        auto *statusWidget = new QWidget();
        auto *statusLayout = new QHBoxLayout(statusWidget);
        statusLayout->setContentsMargins(8, 0, 8, 0);
        auto *badge = new QLabel(e.status, statusWidget);
        badge->setAlignment(Qt::AlignCenter);
        badge->setFixedHeight(22);
        badge->setStyleSheet(e.status == "Active" ?
            "background:#DCFCE7;color:#166534;border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;" :
            "background:#FEF3C7;color:#92400E;border-radius:10px;padding:0 10px;font-size:11px;font-weight:bold;");
        statusLayout->addWidget(badge);
        m_table->setCellWidget(i, 4, statusWidget);

        // Actions
        auto *actWidget = new QWidget();
        auto *actLayout = new QHBoxLayout(actWidget);
        actLayout->setContentsMargins(8, 0, 8, 0);
        auto *viewBtn = new QPushButton("View Details", actWidget);
        viewBtn->setStyleSheet("color:#2563EB;border:none;background:transparent;font-size:12px;font-weight:bold;");
        viewBtn->setCursor(Qt::PointingHandCursor);
        int row = i;
        connect(viewBtn, &QPushButton::clicked, this, [this, row](){ onViewDetails(row); });
        actLayout->addWidget(viewBtn);
        m_table->setCellWidget(i, 5, actWidget);
    }
}

void EmployeesPage::onSearch(const QString &text)
{
    applyFilter(text, m_deptFilter->currentText());
}

void EmployeesPage::onFilterDept(const QString &dept)
{
    applyFilter(m_searchEdit->text(), dept);
}

void EmployeesPage::applyFilter(const QString &search, const QString &dept)
{
    for (int i = 0; i < m_table->rowCount(); i++) {
        bool show = true;
        if (!search.isEmpty()) {
            bool match = m_employees[i].name.contains(search, Qt::CaseInsensitive) ||
                         m_employees[i].department.contains(search, Qt::CaseInsensitive) ||
                         m_employees[i].position.contains(search, Qt::CaseInsensitive);
            if (!match) show = false;
        }
        if (dept != "All Departments" && m_employees[i].department != dept)
            show = false;
        m_table->setRowHidden(i, !show);
    }
}

void EmployeesPage::onAddEmployee()
{
    AddEmployeeDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        auto d = dlg.data();
        if (d.name.isEmpty()) return;
        QString initials;
        for (const QString &p : d.name.split(' '))
            if (!p.isEmpty()) initials += p[0].toUpper();
        QStringList colors = {"#1E40AF","#065F46","#92400E","#5B21B6","#991B1B"};
        m_employees.append({initials.left(2), d.name,
            QString("EMP%1").arg(m_employees.size()+1, 3, 10, QChar('0')),
            d.department, d.position, d.location, d.status,
            colors[m_employees.size() % colors.size()]});
        populateTable();
    }
}

void EmployeesPage::onViewDetails(int row)
{
    Q_UNUSED(row)
    // Can emit signal to navigate to profile page
}
