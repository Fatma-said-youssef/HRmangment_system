#include "sidebarwidget.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QFont>

SidebarWidget::SidebarWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("sidebarWidget");
    setFixedWidth(220);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    m_group = new QButtonGroup(this);
    m_group->setExclusive(true);

    // ── Logo / Brand ──
    auto *brand = new QWidget(this);
    brand->setObjectName("sidebarBrand");
    brand->setFixedHeight(70);
    auto *bLayout = new QHBoxLayout(brand);
    bLayout->setContentsMargins(18, 0, 18, 0);
    bLayout->setSpacing(10);

    auto *logoBox = new QLabel("HR", brand);
    logoBox->setObjectName("sidebarLogo");
    logoBox->setFixedSize(38, 38);
    logoBox->setAlignment(Qt::AlignCenter);

    auto *brandText = new QVBoxLayout();
    auto *brandTitle = new QLabel("HR Management", brand);
    brandTitle->setObjectName("brandTitle");
    auto *brandSub = new QLabel("Workforce Solutions", brand);
    brandSub->setObjectName("brandSub");
    brandText->addWidget(brandTitle);
    brandText->addWidget(brandSub);
    brandText->setSpacing(1);

    bLayout->addWidget(logoBox);
    bLayout->addLayout(brandText);
    m_layout->addWidget(brand);

    // ── Separator ──
    auto *sep = new QFrame(this);
    sep->setFrameShape(QFrame::HLine);
    sep->setObjectName("sidebarSep");
    m_layout->addWidget(sep);

    buildItems();

    m_layout->addStretch();

    // ── Separator ──
    auto *sep2 = new QFrame(this);
    sep2->setFrameShape(QFrame::HLine);
    sep2->setObjectName("sidebarSep");
    m_layout->addWidget(sep2);

    // ── User info ──
    auto *userPanel = new QWidget(this);
    userPanel->setObjectName("userPanel");
    userPanel->setFixedHeight(68);
    auto *uLayout = new QHBoxLayout(userPanel);
    uLayout->setContentsMargins(16, 0, 16, 0);
    uLayout->setSpacing(10);

    m_userAvatarLbl = new QLabel("JD", userPanel);
    m_userAvatarLbl->setObjectName("userAvatar");
    m_userAvatarLbl->setFixedSize(36, 36);
    m_userAvatarLbl->setAlignment(Qt::AlignCenter);

    auto *nameCol = new QVBoxLayout();
    nameCol->setSpacing(1);
    m_userNameLbl = new QLabel("John Doe", userPanel);
    m_userNameLbl->setObjectName("userName");
    m_userRoleLbl = new QLabel("Employee", userPanel);
    m_userRoleLbl->setObjectName("userRole");
    nameCol->addWidget(m_userNameLbl);
    nameCol->addWidget(m_userRoleLbl);

    uLayout->addWidget(m_userAvatarLbl);
    uLayout->addLayout(nameCol);
    m_layout->addWidget(userPanel);

    // Style
    setStyleSheet(R"(
        QWidget#sidebarWidget {
            background: #FFFFFF;
            border-right: 1px solid #E8ECF2;
        }
        QWidget#sidebarBrand { background: #FFFFFF; }
        QLabel#sidebarLogo {
            background: #2563EB;
            border-radius: 10px;
            color: white;
            font-size: 14px;
            font-weight: bold;
        }
        QLabel#brandTitle {
            font-size: 12px;
            font-weight: bold;
            color: #1E293B;
        }
        QLabel#brandSub {
            font-size: 10px;
            color: #94A3B8;
        }
        QFrame#sidebarSep { color: #E8ECF2; }

        QPushButton.navBtn {
            text-align: left;
            padding: 0 18px;
            border: none;
            border-radius: 0;
            font-size: 13px;
            color: #64748B;
            background: transparent;
            height: 44px;
        }
        QPushButton.navBtn:hover {
            background: #F1F5F9;
            color: #1E293B;
        }
        QPushButton.navBtn:checked {
            background: #EEF2FF;
            color: #2563EB;
            border-left: 3px solid #2563EB;
            font-weight: bold;
        }

        QWidget#userPanel { background: #FFFFFF; }
        QLabel#userAvatar {
            background: #2563EB;
            border-radius: 18px;
            color: white;
            font-size: 12px;
            font-weight: bold;
        }
        QLabel#userName {
            font-size: 12px;
            font-weight: bold;
            color: #1E293B;
        }
        QLabel#userRole {
            font-size: 10px;
            color: #94A3B8;
        }
    )");

    connect(m_group, &QButtonGroup::idClicked, this, &SidebarWidget::pageChanged);
}

void SidebarWidget::buildItems()
{
    QVector<SidebarItem> items = {
        {"🏠", "Dashboard",       0},
        {"📄", "Documents",       1},
        {"👤", "My Profile",      2},
        {"⏱", "Time & Attendance",3},
        {"🎓", "Onboarding",      4},
        {"📊", "Performance",     5},
        {"📅", "Leave Management",6},
        {"📢", "News Feed",       7},
        {"🎁", "Benefits",        8},
    };

    for (const auto &item : items) {
        auto *btn = makeNavBtn(item.icon, item.text, item.id);
        m_layout->addWidget(btn);
    }
    // Select first by default
    if (auto *first = m_group->button(0))
        first->setChecked(true);
}

QPushButton *SidebarWidget::makeNavBtn(const QString &icon, const QString &text, int id)
{
    auto *btn = new QPushButton(QString("  %1   %2").arg(icon, text), this);
    btn->setCheckable(true);
    btn->setProperty("class", "navBtn");
    btn->setFixedHeight(44);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(R"(
        QPushButton {
            text-align: left;
            padding-left: 18px;
            border: none;
            font-size: 13px;
            color: #64748B;
            background: transparent;
        }
        QPushButton:hover {
            background: #F1F5F9;
            color: #1E293B;
        }
        QPushButton:checked {
            background: #EEF2FF;
            color: #2563EB;
            border-left: 3px solid #2563EB;
            font-weight: bold;
        }
    )");
    m_group->addButton(btn, id);
    return btn;
}

void SidebarWidget::setCurrentPage(int id)
{
    if (auto *btn = m_group->button(id))
        btn->setChecked(true);
}

void SidebarWidget::setUserName(const QString &name)
{
    m_userNameLbl->setText(name);
    if (!name.isEmpty()) {
        QStringList parts = name.split(' ');
        QString initials;
        for (const QString &p : parts)
            if (!p.isEmpty()) initials += p[0].toUpper();
        m_userAvatarLbl->setText(initials.left(2));
    }
}

void SidebarWidget::setUserRole(const QString &role)
{
    m_userRoleLbl->setText(role);
}
