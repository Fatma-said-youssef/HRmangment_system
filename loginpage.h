#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QButtonGroup>
#include <QFrame>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>

class RoleButton : public QPushButton
{
    Q_OBJECT
public:
    explicit RoleButton(const QString &icon, const QString &title,
                        const QString &subtitle, const QString &color,
                        QWidget *parent = nullptr);
    void setSelected(bool selected);

private:
    QString m_color;
    bool m_selected = false;
    void updateStyle();
};

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);

    enum class UserRole { Administrator, Manager, Employee };
    UserRole selectedRole() const { return m_selectedRole; }
    QString email() const;
    QString password() const;

signals:
    void loginRequested(const QString &email, const QString &password,
                        LoginPage::UserRole role);
    void forgotPasswordClicked();

private slots:
    void onRoleSelected(int id);
    void onSignInClicked();
    void onForgotPasswordClicked();
    void onPasswordToggled(bool checked);

private:
    void setupUi();
    void setupLeftPanel();
    void setupRightPanel();
    void applyStyles();

    // Left panel
    QWidget    *m_leftPanel;
    QLabel     *m_logoLabel;
    QLabel     *m_appNameLabel;
    QLabel     *m_taglineLabel;
    QLabel     *m_featuresLabel;

    // Right panel
    QWidget    *m_rightPanel;
    QLabel     *m_welcomeLabel;
    QLabel     *m_subtitleLabel;
    QLabel     *m_signInAsLabel;

    RoleButton *m_adminBtn;
    RoleButton *m_managerBtn;
    RoleButton *m_employeeBtn;
    QButtonGroup *m_roleGroup;

    QLabel     *m_emailLabel;
    QLineEdit  *m_emailEdit;
    QLabel     *m_passwordLabel;
    QLineEdit  *m_passwordEdit;
    QPushButton *m_eyeBtn;
    QPushButton *m_forgotBtn;
    QPushButton *m_signInBtn;

    UserRole    m_selectedRole = UserRole::Administrator;
};

#endif // LOGINPAGE_H
