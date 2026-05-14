#include "loginpage.h"
#include <QApplication>
#include <QPainter>
#include <QPixmap>
#include <QFont>
#include <QSizePolicy>
#include <QSpacerItem>
#include <QScrollArea>

// ─────────────────────────────────────────────
//  RoleButton
// ─────────────────────────────────────────────
RoleButton::RoleButton(const QString &icon, const QString &title,
                       const QString &subtitle, const QString &color,
                       QWidget *parent)
    : QPushButton(parent), m_color(color)
{
    setCheckable(true);
    setFixedHeight(62);
    setCursor(Qt::PointingHandCursor);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(12);

    // Icon circle
    auto *iconLbl = new QLabel(icon, this);
    iconLbl->setFixedSize(36, 36);
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setObjectName("roleIcon");
    iconLbl->setStyleSheet(QString(
        "QLabel#roleIcon {"
        "  background: %1;"
        "  border-radius: 8px;"
        "  font-size: 18px;"
        "}").arg(color));

    // Text column
    auto *textCol = new QVBoxLayout();
    textCol->setSpacing(1);

    auto *titleLbl = new QLabel(title, this);
    titleLbl->setObjectName("roleTitle");
    QFont tf = titleLbl->font();
    tf.setPointSize(10);
    tf.setWeight(QFont::DemiBold);
    titleLbl->setFont(tf);

    auto *subLbl = new QLabel(subtitle, this);
    subLbl->setObjectName("roleSub");
    QFont sf = subLbl->font();
    sf.setPointSize(8);
    subLbl->setFont(sf);

    textCol->addWidget(titleLbl);
    textCol->addWidget(subLbl);

    // Check icon (right)
    auto *checkLbl = new QLabel("✓", this);
    checkLbl->setObjectName("roleCheck");
    checkLbl->setFixedSize(20, 20);
    checkLbl->setAlignment(Qt::AlignCenter);
    checkLbl->hide();

    layout->addWidget(iconLbl);
    layout->addLayout(textCol);
    layout->addStretch();
    layout->addWidget(checkLbl);

    updateStyle();
}

void RoleButton::setSelected(bool selected)
{
    m_selected = selected;
    setChecked(selected);

    // Show/hide check
    auto *check = findChild<QLabel *>("roleCheck");
    if (check) check->setVisible(selected);

    updateStyle();
}

void RoleButton::updateStyle()
{
    if (m_selected) {
        setStyleSheet(QString(
            "RoleButton {"
            "  background: #EBF3FD;"
            "  border: 2px solid #1E6FCC;"
            "  border-radius: 10px;"
            "}"
            "QLabel#roleTitle { color: #1E3A5F; }"
            "QLabel#roleSub   { color: #4A7EAA; }"
            "QLabel#roleCheck { color: #1E6FCC; font-weight: bold; font-size: 13px; }"
        ));
    } else {
        setStyleSheet(
            "RoleButton {"
            "  background: #FFFFFF;"
            "  border: 1px solid #D8DDE6;"
            "  border-radius: 10px;"
            "}"
            "RoleButton:hover {"
            "  background: #F5F8FC;"
            "  border: 1px solid #A8C0DC;"
            "}"
            "QLabel#roleTitle { color: #2B3748; }"
            "QLabel#roleSub   { color: #6B7A90; }"
        );
    }
}

// ─────────────────────────────────────────────
//  LoginPage
// ─────────────────────────────────────────────
LoginPage::LoginPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
    applyStyles();
}

void LoginPage::setupUi()
{
    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    setupLeftPanel();
    setupRightPanel();

    mainLayout->addWidget(m_leftPanel, 45);
    mainLayout->addWidget(m_rightPanel, 55);
}

void LoginPage::setupLeftPanel()
{
    m_leftPanel = new QWidget(this);
    m_leftPanel->setObjectName("leftPanel");

    auto *layout = new QVBoxLayout(m_leftPanel);
    layout->setContentsMargins(50, 60, 50, 50);
    layout->setSpacing(0);

    // Logo
    m_logoLabel = new QLabel("HR", m_leftPanel);
    m_logoLabel->setObjectName("logoLabel");
    m_logoLabel->setFixedSize(56, 56);
    m_logoLabel->setAlignment(Qt::AlignCenter);

    // App name
    m_appNameLabel = new QLabel("HR Management\nWorkforce Solutions", m_leftPanel);
    m_appNameLabel->setObjectName("appNameLabel");

    // Tagline
    m_taglineLabel = new QLabel(
        "Streamline your HR operations\nwith a powerful all-in-one platform.",
        m_leftPanel);
    m_taglineLabel->setObjectName("taglineLabel");
    m_taglineLabel->setWordWrap(true);

    // Features list
    QStringList features = {
        "Employee Directory & Profiles",
        "Attendance & Leave Management",
        "Payroll & Compliance",
        "Recruitment & Performance",
        "Benefits Administration"
    };

    m_featuresLabel = new QLabel(m_leftPanel);
    QString featHtml;
    for (const QString &f : features)
        featHtml += QString("<p style='margin:6px 0;'>✦ &nbsp;%1</p>").arg(f);
    m_featuresLabel->setObjectName("featuresLabel");
    m_featuresLabel->setText(featHtml);
    m_featuresLabel->setTextFormat(Qt::RichText);

    layout->addWidget(m_logoLabel);
    layout->addSpacing(28);
    layout->addWidget(m_appNameLabel);
    layout->addSpacing(14);
    layout->addWidget(m_taglineLabel);
    layout->addSpacing(40);
    layout->addWidget(m_featuresLabel);
    layout->addStretch();
}

void LoginPage::setupRightPanel()
{
    m_rightPanel = new QWidget(this);
    m_rightPanel->setObjectName("rightPanel");

    auto *outerLayout = new QVBoxLayout(m_rightPanel);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setAlignment(Qt::AlignCenter);

    // Card container
    auto *card = new QFrame(m_rightPanel);
    card->setObjectName("loginCard");
    card->setFixedWidth(420);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(36, 36, 36, 36);
    layout->setSpacing(0);

    // Welcome text
    m_welcomeLabel = new QLabel("Welcome Back", card);
    m_welcomeLabel->setObjectName("welcomeLabel");
    m_welcomeLabel->setAlignment(Qt::AlignCenter);

    m_subtitleLabel = new QLabel("Sign in to your HR Management account", card);
    m_subtitleLabel->setObjectName("subtitleLabel");
    m_subtitleLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(m_welcomeLabel);
    layout->addSpacing(6);
    layout->addWidget(m_subtitleLabel);
    layout->addSpacing(28);

    // Sign in as label
    m_signInAsLabel = new QLabel("Sign in as:", card);
    m_signInAsLabel->setObjectName("sectionLabel");
    layout->addWidget(m_signInAsLabel);
    layout->addSpacing(10);

    // Role buttons
    m_adminBtn    = new RoleButton("🛡", "Administrator",
                                   "Full system access and management",
                                   "#DBEAFE", card);
    m_managerBtn  = new RoleButton("👥", "Manager",
                                   "Team and department management",
                                   "#D1FAE5", card);
    m_employeeBtn = new RoleButton("🎒", "Employee",
                                   "Personal attendance and tasks",
                                   "#EDE9FE", card);

    m_roleGroup = new QButtonGroup(this);
    m_roleGroup->addButton(m_adminBtn,    0);
    m_roleGroup->addButton(m_managerBtn,  1);
    m_roleGroup->addButton(m_employeeBtn, 2);
    m_roleGroup->setExclusive(true);

    m_adminBtn->setSelected(true);   // default

    connect(m_roleGroup, &QButtonGroup::idClicked,
            this, &LoginPage::onRoleSelected);

    layout->addWidget(m_adminBtn);
    layout->addSpacing(8);
    layout->addWidget(m_managerBtn);
    layout->addSpacing(8);
    layout->addWidget(m_employeeBtn);
    layout->addSpacing(22);

    // Email
    m_emailLabel = new QLabel("Email Address", card);
    m_emailLabel->setObjectName("fieldLabel");
    m_emailEdit  = new QLineEdit(card);
    m_emailEdit->setObjectName("fieldEdit");
    m_emailEdit->setPlaceholderText("Enter your email");
    m_emailEdit->setFixedHeight(44);

    layout->addWidget(m_emailLabel);
    layout->addSpacing(6);
    layout->addWidget(m_emailEdit);
    layout->addSpacing(16);

    // Password
    m_passwordLabel = new QLabel("Password", card);
    m_passwordLabel->setObjectName("fieldLabel");

    auto *pwRow = new QHBoxLayout();
    pwRow->setSpacing(0);
    m_passwordEdit = new QLineEdit(card);
    m_passwordEdit->setObjectName("fieldEdit");
    m_passwordEdit->setPlaceholderText("Enter your password");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setFixedHeight(44);

    m_eyeBtn = new QPushButton("👁", card);
    m_eyeBtn->setObjectName("eyeBtn");
    m_eyeBtn->setCheckable(true);
    m_eyeBtn->setFixedSize(44, 44);
    m_eyeBtn->setCursor(Qt::PointingHandCursor);
    connect(m_eyeBtn, &QPushButton::toggled,
            this, &LoginPage::onPasswordToggled);

    pwRow->addWidget(m_passwordEdit);
    pwRow->addWidget(m_eyeBtn);

    layout->addWidget(m_passwordLabel);
    layout->addSpacing(6);
    layout->addLayout(pwRow);
    layout->addSpacing(8);

    // Forgot password
    m_forgotBtn = new QPushButton("Forgot your password?", card);
    m_forgotBtn->setObjectName("forgotBtn");
    m_forgotBtn->setCursor(Qt::PointingHandCursor);
    m_forgotBtn->setFlat(true);
    auto *forgotRow = new QHBoxLayout();
    forgotRow->addStretch();
    forgotRow->addWidget(m_forgotBtn);
    connect(m_forgotBtn, &QPushButton::clicked,
            this, &LoginPage::onForgotPasswordClicked);

    layout->addLayout(forgotRow);
    layout->addSpacing(20);

    // Sign in button
    m_signInBtn = new QPushButton("Sign In  →", card);
    m_signInBtn->setObjectName("signInBtn");
    m_signInBtn->setFixedHeight(48);
    m_signInBtn->setCursor(Qt::PointingHandCursor);
    connect(m_signInBtn, &QPushButton::clicked,
            this, &LoginPage::onSignInClicked);

    layout->addWidget(m_signInBtn);

    outerLayout->addWidget(card, 0, Qt::AlignCenter);
}

void LoginPage::applyStyles()
{
    setStyleSheet(R"(
        /* Window background */
        LoginPage {
            background: #F0F4F8;
        }

        /* ── Left panel ── */
        QWidget#leftPanel {
            background: #1C2E4A;
        }

        QLabel#logoLabel {
            background: #2D6FCC;
            border-radius: 14px;
            color: white;
            font-size: 20px;
            font-weight: bold;
        }

        QLabel#appNameLabel {
            color: #FFFFFF;
            font-size: 24px;
            font-weight: bold;
            line-height: 1.3;
        }

        QLabel#taglineLabel {
            color: #8EAAC8;
            font-size: 13px;
        }

        QLabel#featuresLabel {
            color: #A8C5E0;
            font-size: 13px;
        }

        /* ── Right panel ── */
        QWidget#rightPanel {
            background: #F0F4F8;
        }

        QFrame#loginCard {
            background: #FFFFFF;
            border-radius: 16px;
            border: 1px solid #E2E8F0;
        }

        QLabel#welcomeLabel {
            font-size: 22px;
            font-weight: bold;
            color: #1A202C;
        }

        QLabel#subtitleLabel {
            font-size: 13px;
            color: #718096;
        }

        QLabel#sectionLabel {
            font-size: 13px;
            font-weight: bold;
            color: #2D3748;
        }

        QLabel#fieldLabel {
            font-size: 13px;
            font-weight: bold;
            color: #2D3748;
        }

        QLineEdit#fieldEdit {
            background: #F7FAFC;
            border: 1px solid #CBD5E0;
            border-radius: 8px;
            padding: 0 12px;
            font-size: 13px;
            color: #2D3748;
        }

        QLineEdit#fieldEdit:focus {
            border: 2px solid #2D6FCC;
            background: #FFFFFF;
        }

        QPushButton#eyeBtn {
            background: #F7FAFC;
            border: 1px solid #CBD5E0;
            border-left: none;
            border-radius: 0 8px 8px 0;
            font-size: 16px;
        }

        QPushButton#forgotBtn {
            color: #2D6FCC;
            font-size: 12px;
            background: transparent;
            border: none;
        }

        QPushButton#forgotBtn:hover {
            color: #1A56AA;
            text-decoration: underline;
        }

        QPushButton#signInBtn {
            background: #2D6FCC;
            color: white;
            border: none;
            border-radius: 10px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton#signInBtn:hover {
            background: #245DB5;
        }

        QPushButton#signInBtn:pressed {
            background: #1A4A8A;
        }
    )");
}

// ─── Slots ────────────────────────────────────
void LoginPage::onRoleSelected(int id)
{
    m_adminBtn->setSelected(id == 0);
    m_managerBtn->setSelected(id == 1);
    m_employeeBtn->setSelected(id == 2);

    switch (id) {
    case 0: m_selectedRole = UserRole::Administrator; break;
    case 1: m_selectedRole = UserRole::Manager;       break;
    case 2: m_selectedRole = UserRole::Employee;      break;
    }
}

void LoginPage::onSignInClicked()
{
    emit loginRequested(m_emailEdit->text(),
                        m_passwordEdit->text(),
                        m_selectedRole);
}

void LoginPage::onForgotPasswordClicked()
{
    emit forgotPasswordClicked();
}

void LoginPage::onPasswordToggled(bool checked)
{
    m_passwordEdit->setEchoMode(checked ? QLineEdit::Normal
                                        : QLineEdit::Password);
}

QString LoginPage::email()    const { return m_emailEdit->text(); }
QString LoginPage::password() const { return m_passwordEdit->text(); }
