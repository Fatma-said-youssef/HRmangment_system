#include "profilepage.h"
#include <QGridLayout>
#include <QFormLayout>

ProfilePage::ProfilePage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void ProfilePage::setupUi()
{
    setObjectName("profilePage");
    setStyleSheet("QWidget#profilePage{background:#F8FAFC;}");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32,28,32,28);
    mainLayout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("My Profile", this);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Manage your personal information and contact details.", this);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle); titleCol->addWidget(pageSub); titleCol->setSpacing(2);

    auto *editBtn = new QPushButton("✏  Edit Profile", this);
    editBtn->setFixedHeight(40);
    editBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:8px;"
                           "padding:0 18px;font-size:13px;font-weight:bold;");
    editBtn->setCursor(Qt::PointingHandCursor);
    connect(editBtn, &QPushButton::clicked, this, &ProfilePage::onEditProfile);

    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    headerRow->addWidget(editBtn);
    mainLayout->addLayout(headerRow);

    // ── Content row ──
    auto *contentRow = new QHBoxLayout();
    contentRow->setSpacing(16);

    // Left panel: nav + avatar
    auto *leftPanel = new QWidget(this);
    leftPanel->setFixedWidth(240);
    auto *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0,0,0,0);
    leftLayout->setSpacing(12);

    // Nav card
    auto *navCard = new QFrame(leftPanel);
    navCard->setObjectName("navCard");
    auto *navLayout = new QVBoxLayout(navCard);
    navLayout->setContentsMargins(8,8,8,8);
    navLayout->setSpacing(2);

    QStringList navItems = {"👤  Personal Info","📍  Contact Details",
                            "⚠   Emergency Contact","💼  Employment"};
    for (int i = 0; i < 4; i++) {
        m_navBtns[i] = new QPushButton(navItems[i], navCard);
        m_navBtns[i]->setCheckable(true);
        m_navBtns[i]->setCursor(Qt::PointingHandCursor);
        m_navBtns[i]->setFixedHeight(40);
        m_navBtns[i]->setStyleSheet(R"(
            QPushButton{text-align:left;padding-left:12px;border:none;border-radius:8px;
                        font-size:12px;color:#64748B;background:transparent;}
            QPushButton:hover{background:#F1F5F9;color:#1E293B;}
            QPushButton:checked{background:#EEF2FF;color:#2563EB;font-weight:bold;}
        )");
        int id = i;
        connect(m_navBtns[i], &QPushButton::clicked, this, [this,id](){ onNavSelected(id); });
        navLayout->addWidget(m_navBtns[i]);
    }
    m_navBtns[0]->setChecked(true);
    navCard->setStyleSheet("QFrame#navCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");

    // Avatar card
    auto *avatarCard = new QFrame(leftPanel);
    avatarCard->setObjectName("avatarCard");
    auto *avLayout = new QVBoxLayout(avatarCard);
    avLayout->setContentsMargins(16,20,16,20);
    avLayout->setAlignment(Qt::AlignCenter);
    avLayout->setSpacing(8);

    m_avatarLbl = new QLabel("JD", avatarCard);
    m_avatarLbl->setFixedSize(72,72);
    m_avatarLbl->setAlignment(Qt::AlignCenter);
    m_avatarLbl->setStyleSheet("background:#2563EB;border-radius:36px;color:white;"
                               "font-size:24px;font-weight:bold;");

    m_nameLbl = new QLabel("John Doe", avatarCard);
    m_nameLbl->setAlignment(Qt::AlignCenter);
    m_nameLbl->setStyleSheet("font-size:14px;font-weight:bold;color:#1E293B;");

    m_roleLbl = new QLabel("Senior Software Engineer", avatarCard);
    m_roleLbl->setAlignment(Qt::AlignCenter);
    m_roleLbl->setWordWrap(true);
    m_roleLbl->setStyleSheet("font-size:11px;color:#64748B;");

    m_empIdLbl = new QLabel("EMP-2024-1234", avatarCard);
    m_empIdLbl->setAlignment(Qt::AlignCenter);
    m_empIdLbl->setStyleSheet("font-size:11px;color:#94A3B8;");

    avLayout->addWidget(m_avatarLbl, 0, Qt::AlignCenter);
    avLayout->addWidget(m_nameLbl);
    avLayout->addWidget(m_roleLbl);
    avLayout->addWidget(m_empIdLbl);
    avatarCard->setStyleSheet("QFrame#avatarCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");

    leftLayout->addWidget(navCard);
    leftLayout->addWidget(avatarCard);
    leftLayout->addStretch();

    // Right stacked widget
    m_stack = new QStackedWidget(this);
    m_stack->setStyleSheet("QStackedWidget{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    m_stack->addWidget(buildPersonalInfo());
    m_stack->addWidget(buildContactDetails());
    m_stack->addWidget(buildEmergencyContact());
    m_stack->addWidget(buildEmploymentInfo());

    contentRow->addWidget(leftPanel);
    contentRow->addWidget(m_stack, 1);
    mainLayout->addLayout(contentRow);
}

// ── Helper: read-only info row ────────────────────────────────────────────────
static QWidget *makeField(const QString &label, const QString &value,
                          const QString &icon = "", QWidget *parent = nullptr)
{
    auto *w = new QWidget(parent);
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(0,0,0,8);
    l->setSpacing(4);
    auto *lbl = new QLabel(label, w);
    lbl->setStyleSheet("font-size:11px;font-weight:bold;color:#374151;");
    auto *valW = new QWidget(w);
    valW->setStyleSheet("background:#F7FAFC;border:1px solid #CBD5E0;border-radius:8px;");
    valW->setFixedHeight(40);
    auto *vl = new QHBoxLayout(valW);
    vl->setContentsMargins(12,0,12,0);
    if (!icon.isEmpty()) {
        auto *ic = new QLabel(icon, valW); ic->setStyleSheet("font-size:14px;");
        vl->addWidget(ic);
    }
    auto *val = new QLabel(value, valW);
    val->setStyleSheet("font-size:13px;color:#2D3748;");
    vl->addWidget(val);
    vl->addStretch();
    l->addWidget(lbl); l->addWidget(valW);
    return w;
}

QWidget *ProfilePage::buildPersonalInfo()
{
    auto *w = new QWidget();
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(28,24,28,24);
    l->setSpacing(0);

    auto *hdr = new QHBoxLayout();
    auto *ic = new QLabel("👤", w); ic->setStyleSheet("font-size:18px;");
    auto *t = new QLabel("Personal Info", w);
    t->setStyleSheet("font-size:15px;font-weight:bold;color:#1E293B;margin-left:8px;");
    hdr->addWidget(ic); hdr->addWidget(t); hdr->addStretch();
    l->addLayout(hdr);
    l->addSpacing(20);

    auto *grid = new QGridLayout(); grid->setSpacing(12);
    grid->addWidget(makeField("First Name",   "John",         "", w), 0, 0);
    grid->addWidget(makeField("Last Name",    "Doe",          "", w), 0, 1);
    grid->addWidget(makeField("Date of Birth","March 15, 1990","",w), 1, 0);
    grid->addWidget(makeField("Gender",       "Male",         "", w), 1, 1);
    grid->addWidget(makeField("Nationality",  "American",     "", w), 2, 0);
    grid->addWidget(makeField("Blood Group",  "O+",           "", w), 2, 1);
    l->addLayout(grid);
    l->addStretch();
    return w;
}

QWidget *ProfilePage::buildContactDetails()
{
    auto *w = new QWidget();
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(28,24,28,24);
    l->setSpacing(0);

    auto *hdr = new QHBoxLayout();
    auto *ic = new QLabel("📍", w); ic->setStyleSheet("font-size:18px;");
    auto *t  = new QLabel("Contact Details", w);
    t->setStyleSheet("font-size:15px;font-weight:bold;color:#1E293B;margin-left:8px;");
    hdr->addWidget(ic); hdr->addWidget(t); hdr->addStretch();
    l->addLayout(hdr);
    l->addSpacing(20);

    l->addWidget(makeField("Email Address",  "john.doe@company.com", "✉", w));
    l->addWidget(makeField("Phone Number",   "+1 (555) 123-4567",   "📞", w));
    l->addWidget(makeField("Street Address", "123 Main Street",     "",   w));

    auto *grid = new QGridLayout(); grid->setSpacing(12);
    grid->addWidget(makeField("City",            "San Francisco", "", w), 0, 0);
    grid->addWidget(makeField("State/Province",  "California",   "", w), 0, 1);
    grid->addWidget(makeField("ZIP/Postal Code", "94102",        "", w), 1, 0);
    grid->addWidget(makeField("Country",         "United States","", w), 1, 1);
    l->addLayout(grid);
    l->addStretch();
    return w;
}

QWidget *ProfilePage::buildEmergencyContact()
{
    auto *w = new QWidget();
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(28,24,28,24);
    l->setSpacing(0);

    auto *hdr = new QHBoxLayout();
    auto *ic = new QLabel("⚠", w); ic->setStyleSheet("font-size:18px;color:#2563EB;");
    auto *t  = new QLabel("Emergency Contact", w);
    t->setStyleSheet("font-size:15px;font-weight:bold;color:#1E293B;margin-left:8px;");
    hdr->addWidget(ic); hdr->addWidget(t); hdr->addStretch();
    l->addLayout(hdr);
    l->addSpacing(20);

    l->addWidget(makeField("Contact Name",  "Jane Doe",              "",   w));
    l->addWidget(makeField("Relationship",  "Spouse",                "",   w));
    l->addWidget(makeField("Phone Number",  "+1 (555) 987-6543",    "📞",  w));
    l->addWidget(makeField("Email Address", "jane.doe@email.com",   "✉",   w));
    l->addStretch();
    return w;
}

QWidget *ProfilePage::buildEmploymentInfo()
{
    auto *w = new QWidget();
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(28,24,28,24);
    l->setSpacing(0);

    auto *hdr = new QHBoxLayout();
    auto *ic = new QLabel("💼", w); ic->setStyleSheet("font-size:18px;");
    auto *t  = new QLabel("Employment Details", w);
    t->setStyleSheet("font-size:15px;font-weight:bold;color:#1E293B;margin-left:8px;");
    hdr->addWidget(ic); hdr->addWidget(t); hdr->addStretch();
    l->addLayout(hdr);
    l->addSpacing(20);

    auto *grid = new QGridLayout(); grid->setSpacing(12);
    grid->addWidget(makeField("Employee ID",   "EMP-2024-1234",          "", w), 0, 0);
    grid->addWidget(makeField("Join Date",     "January 15, 2024",       "", w), 0, 1);
    grid->addWidget(makeField("Department",    "Engineering",             "", w), 1, 0);
    grid->addWidget(makeField("Position",      "Senior Software Engineer","", w), 1, 1);
    grid->addWidget(makeField("Manager",       "Sarah Johnson",           "", w), 2, 0);
    grid->addWidget(makeField("Work Location", "San Francisco, CA",       "", w), 2, 1);
    grid->addWidget(makeField("Employment Type","Full-time",              "", w), 3, 0);
    grid->addWidget(makeField("Status",        "Active",                  "", w), 3, 1);
    l->addLayout(grid);
    l->addStretch();
    return w;
}

void ProfilePage::onNavSelected(int id)
{
    for (int i = 0; i < 4; i++)
        m_navBtns[i]->setChecked(i == id);
    m_stack->setCurrentIndex(id);
}

void ProfilePage::onEditProfile()
{
    // Toggle fields to editable mode (simplified)
}

void ProfilePage::setUserName(const QString &name)
{
    m_nameLbl->setText(name);
    QString initials;
    for (const QString &p : name.split(' '))
        if (!p.isEmpty()) initials += p[0].toUpper();
    m_avatarLbl->setText(initials.left(2));
}

void ProfilePage::setUserRole(const QString &role)  { m_roleLbl->setText(role); }
void ProfilePage::setUserEmail(const QString &email) { Q_UNUSED(email) }
