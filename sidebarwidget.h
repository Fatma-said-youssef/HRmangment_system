#ifndef SIDEBARWIDGET_H
#define SIDEBARWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QVector>

struct SidebarItem {
    QString icon;
    QString text;
    int     id;
};

class SidebarWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SidebarWidget(QWidget *parent = nullptr);

    void setCurrentPage(int id);
    void setUserName(const QString &name);
    void setUserRole(const QString &role);

signals:
    void pageChanged(int id);

private:
    void buildItems();
    QPushButton *makeNavBtn(const QString &icon, const QString &text, int id);

    QVBoxLayout  *m_layout;
    QButtonGroup *m_group;
    QLabel       *m_userNameLbl;
    QLabel       *m_userRoleLbl;
    QLabel       *m_userAvatarLbl;
};

#endif // SIDEBARWIDGET_H
