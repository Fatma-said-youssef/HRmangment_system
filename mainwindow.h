#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

class LoginPage;
class SidebarWidget;
class DashboardPage;
class DocumentsPage;
class ProfilePage;
class AttendancePage;
class OnboardingPage;
class PerformancePage;
class LeavePage;
class NewsFeedPage;
class BenefitsPage;
class EmployeesPage;
class RecruitmentPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoginSuccess(const QString &email, const QString &password, int role);
    void onPageChanged(int id);

private:
    void setupLoginView();
    void setupMainView();
    void showMainApp(const QString &userName, const QString &userRole);

    // ── Top-level stacked widget (Login ↔ Main App) ──
    QStackedWidget *m_rootStack;

    // ── Login ──
    LoginPage      *m_loginPage;

    // ── Main app shell ──
    QWidget        *m_mainShell;
    SidebarWidget  *m_sidebar;
    QStackedWidget *m_pageStack;

    // ── Pages ──
    DashboardPage  *m_dashboard;
    DocumentsPage  *m_documents;
    ProfilePage    *m_profile;
    AttendancePage *m_attendance;
    OnboardingPage *m_onboarding;
    PerformancePage*m_performance;
    LeavePage      *m_leave;
    NewsFeedPage   *m_newsFeed;
    BenefitsPage   *m_benefits;
    EmployeesPage  *m_employees;
    RecruitmentPage*m_recruitment;
};

#endif // MAINWINDOW_H
