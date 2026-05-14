#ifndef NEWSFEEDPAGE_H
#define NEWSFEEDPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QScrollArea>
#include <QDialog>

class NewsFeedPage : public QWidget
{
    Q_OBJECT
public:
    explicit NewsFeedPage(QWidget *parent = nullptr);

private slots:
    void onPost();
    void onLike(int id);

private:
    void setupUi();
    QWidget *buildPostCard(int id, const QString &authorInitials,
                           const QString &authorName, const QString &role,
                           const QString &time, const QString &content,
                           const QString &tag, const QString &tagColor,
                           int likes, bool liked = false);
    QWidget *buildAnnouncement(const QString &icon, const QString &title,
                               const QString &content, const QString &date,
                               const QString &bg);

    QTextEdit    *m_postEdit;
    QVBoxLayout  *m_feedLayout;
    QWidget      *m_feedContainer;
};

#endif // NEWSFEEDPAGE_H
