#include "mainwindow.h"

#include "loginpage.h"
#include "sidebarwidget.h"
#include "dashboardpage.h"
#include "documentspage.h"
#include "profilepage.h"
#include "attendancepage.h"
#include "onboardingpage.h"
#include "performancepage.h"
#include "leavepage.h"
#include "newsfeedpage.h"
#include "benefitspage.h"
#include "employeespage.h"
#include "recruitmentpage.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QApplication>
#include <QScreen>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("HR Management — Workforce Solutions");
    setMinimumSize(1100, 700);

    // Centre the window on screen
    QRect sr = QApplication::primaryScreen()->availableGeometry();
    resize(1280, 800);
    move(sr.center() - rect().center());

    // Root stacked widget: index 0 = Login, index 1 = Main App
    m_rootStack = new QStackedWidget(this);
    setCentralWidget(m_rootStack);

    setupLoginView();
    setupMainView();

    m_rootStack->setCurrentIndex(0);   // show login first
}

MainWindow::~MainWindow() {}

// ─────────────────────────────────────────────────────────────────────────────
//  Login view
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::setupLoginView()
{
    m_loginPage = new LoginPage(this);
    m_rootStack->addWidget(m_loginPage);   // index 0

    // Connect loginRequested → onLoginSuccess
    connect(m_loginPage, &LoginPage::loginRequested,
            this, [this](const QString &email, const QString &password,
                          LoginPage::UserRole role){
        // Accept any non-empty email+password (demo mode)
        if (email.isEmpty() || password.isEmpty()) return;
        QString userName = "John Doe";
        QString userRole;
        switch (role) {
            case LoginPage::UserRole::Administrator: userRole = "Administrator"; break;
            case LoginPage::UserRole::Manager:       userRole = "Manager";       break;
            case LoginPage::UserRole::Employee:      userRole = "Employee";      break;
        }
        showMainApp(userName, userRole);
    });
}

// ─────────────────────────────────────────────────────────────────────────────
//  Main application shell
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::setupMainView()
{
    m_mainShell = new QWidget(this);
    m_rootStack->addWidget(m_mainShell);   // index 1

    auto *shellLayout = new QHBoxLayout(m_mainShell);
    shellLayout->setContentsMargins(0,0,0,0);
    shellLayout->setSpacing(0);

    // Sidebar
    m_sidebar = new SidebarWidget(m_mainShell);
    shellLayout->addWidget(m_sidebar);

    // Page stack (Employee-facing pages: ids 0-8 match sidebar)
    m_pageStack = new QStackedWidget(m_mainShell);
    shellLayout->addWidget(m_pageStack, 1);

    // 0 – Dashboard
    m_dashboard   = new DashboardPage(m_mainShell);
    m_pageStack->addWidget(m_dashboard);

    // 1 – Documents
    m_documents   = new DocumentsPage(m_mainShell);
    m_pageStack->addWidget(m_documents);

    // 2 – My Profile
    m_profile     = new ProfilePage(m_mainShell);
    m_pageStack->addWidget(m_profile);

    // 3 – Time & Attendance
    m_attendance  = new AttendancePage(m_mainShell);
    m_pageStack->addWidget(m_attendance);

    // 4 – Onboarding
    m_onboarding  = new OnboardingPage(m_mainShell);
    m_pageStack->addWidget(m_onboarding);

    // 5 – Performance
    m_performance = new PerformancePage(m_mainShell);
    m_pageStack->addWidget(m_performance);

    // 6 – Leave Management
    m_leave       = new LeavePage(m_mainShell);
    m_pageStack->addWidget(m_leave);

    // 7 – News Feed
    m_newsFeed    = new NewsFeedPage(m_mainShell);
    m_pageStack->addWidget(m_newsFeed);

    // 8 – Benefits
    m_benefits    = new BenefitsPage(m_mainShell);
    m_pageStack->addWidget(m_benefits);

    // Extra pages accessible from Employee Directory (not in sidebar directly,
    // but we add them so they can be shown if needed)
    m_employees   = new EmployeesPage(m_mainShell);
    m_pageStack->addWidget(m_employees);    // index 9

    m_recruitment = new RecruitmentPage(m_mainShell);
    m_pageStack->addWidget(m_recruitment);  // index 10

    // Wire sidebar → page stack
    connect(m_sidebar, &SidebarWidget::pageChanged, this, &MainWindow::onPageChanged);

    // Default page
    m_pageStack->setCurrentIndex(0);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Slots
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::showMainApp(const QString &userName, const QString &userRole)
{
    m_sidebar->setUserName(userName);
    m_sidebar->setUserRole(userRole);
    m_profile->setUserName(userName);
    m_profile->setUserRole(userRole.isEmpty() ? "Employee" :
                           (userRole == "Administrator" ? "HR Administrator" :
                            userRole == "Manager"       ? "Team Manager"     :
                                                          "Employee"));
    m_rootStack->setCurrentIndex(1);
}

void MainWindow::onPageChanged(int id)
{
    if (id >= 0 && id < m_pageStack->count())
        m_pageStack->setCurrentIndex(id);
}

void MainWindow::onLoginSuccess(const QString &email, const QString &password, int role)
{
    Q_UNUSED(email) Q_UNUSED(password) Q_UNUSED(role)
}
