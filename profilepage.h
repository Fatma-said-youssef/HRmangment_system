#ifndef PROFILEPAGE_H
#define PROFILEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QStackedWidget>
#include <QScrollArea>

class ProfilePage : public QWidget
{
    Q_OBJECT
public:
    explicit ProfilePage(QWidget *parent = nullptr);

    void setUserName(const QString &name);
    void setUserRole(const QString &role);
    void setUserEmail(const QString &email);

private slots:
    void onEditProfile();
    void onNavSelected(int id);

private:
    void setupUi();
    QWidget *buildPersonalInfo();
    QWidget *buildContactDetails();
    QWidget *buildEmergencyContact();
    QWidget *buildEmploymentInfo();

    // Nav buttons
    QPushButton *m_navBtns[4];
    QStackedWidget *m_stack;

    // Info labels (for setUserName/etc)
    QLabel *m_avatarLbl;
    QLabel *m_nameLbl;
    QLabel *m_roleLbl;
    QLabel *m_empIdLbl;

    // Personal info fields
    QLineEdit *m_firstNameEdit, *m_lastNameEdit,
              *m_dobEdit, *m_genderEdit,
              *m_nationalityEdit, *m_bloodEdit;

    // Contact fields
    QLineEdit *m_emailEdit, *m_phoneEdit,
              *m_streetEdit, *m_cityEdit,
              *m_stateEdit,  *m_zipEdit, *m_countryEdit;
};

#endif // PROFILEPAGE_H
