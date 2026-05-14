#include "newsfeedpage.h"
#include <QDateTime>

NewsFeedPage::NewsFeedPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
}

void NewsFeedPage::setupUi()
{
    setObjectName("newsPage");
    setStyleSheet("QWidget#newsPage{background:#F8FAFC;}");

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *container = new QWidget();
    scroll->setWidget(container);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->addWidget(scroll);

    auto *layout = new QVBoxLayout(container);
    layout->setContentsMargins(32,28,32,28);
    layout->setSpacing(20);

    // ── Header ──
    auto *headerRow = new QHBoxLayout();
    auto *titleCol  = new QVBoxLayout();
    auto *pageTitle = new QLabel("News Feed", container);
    pageTitle->setStyleSheet("font-size:22px;font-weight:bold;color:#1E293B;");
    auto *pageSub   = new QLabel("Stay updated with company news and announcements", container);
    pageSub->setStyleSheet("font-size:12px;color:#94A3B8;");
    titleCol->addWidget(pageTitle); titleCol->addWidget(pageSub); titleCol->setSpacing(2);
    headerRow->addLayout(titleCol);
    headerRow->addStretch();
    layout->addLayout(headerRow);

    // ── Content row ──
    auto *contentRow = new QHBoxLayout();
    contentRow->setSpacing(16);

    // Left: feed
    auto *feedSide = new QWidget(container);
    auto *feedSideLayout = new QVBoxLayout(feedSide);
    feedSideLayout->setContentsMargins(0,0,0,0);
    feedSideLayout->setSpacing(14);

    // Post composer
    auto *composer = new QFrame(feedSide);
    composer->setObjectName("composerCard");
    auto *compLayout = new QVBoxLayout(composer);
    compLayout->setContentsMargins(18,16,18,16);
    compLayout->setSpacing(10);

    auto *compTopRow = new QHBoxLayout();
    auto *myAv = new QLabel("JD", composer);
    myAv->setFixedSize(36,36);
    myAv->setAlignment(Qt::AlignCenter);
    myAv->setStyleSheet("background:#2563EB;border-radius:18px;color:white;"
                        "font-size:12px;font-weight:bold;");

    m_postEdit = new QTextEdit(composer);
    m_postEdit->setPlaceholderText("Share something with your team...");
    m_postEdit->setFixedHeight(80);
    m_postEdit->setStyleSheet("border:1px solid #CBD5E0;border-radius:8px;padding:8px;"
                              "font-size:13px;background:#F7FAFC;");
    compTopRow->addWidget(myAv);
    compTopRow->addWidget(m_postEdit);
    compLayout->addLayout(compTopRow);

    auto *compBtnRow = new QHBoxLayout();
    compBtnRow->addStretch();
    auto *postBtn = new QPushButton("📢  Post", composer);
    postBtn->setFixedHeight(36);
    postBtn->setStyleSheet("background:#2563EB;color:white;border:none;border-radius:7px;"
                           "padding:0 18px;font-size:13px;font-weight:bold;");
    postBtn->setCursor(Qt::PointingHandCursor);
    connect(postBtn, &QPushButton::clicked, this, &NewsFeedPage::onPost);
    compBtnRow->addWidget(postBtn);
    compLayout->addLayout(compBtnRow);
    composer->setStyleSheet("QFrame#composerCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    feedSideLayout->addWidget(composer);

    // Feed container
    m_feedContainer = new QWidget(feedSide);
    m_feedLayout    = new QVBoxLayout(m_feedContainer);
    m_feedLayout->setContentsMargins(0,0,0,0);
    m_feedLayout->setSpacing(12);

    m_feedLayout->addWidget(buildPostCard(1,"HR","HR Department","Human Resources","2 hours ago",
        "🎉 We're excited to welcome Emma Davis to the Product team as our new Product Manager! "
        "Emma brings 8 years of experience in product development. Please give her a warm welcome!",
        "Announcement","#DBEAFE",24));

    m_feedLayout->addWidget(buildPostCard(2,"SJ","Sarah Johnson","HR Admin","4 hours ago",
        "📊 Q1 2026 Performance review cycle starts next week. All managers please ensure "
        "you complete your team reviews by April 15th. Templates have been shared via email.",
        "Performance","#DCFCE7",18));

    m_feedLayout->addWidget(buildPostCard(3,"MT","Michael Turner","IT Department","Yesterday",
        "🔧 Scheduled system maintenance this Saturday from 2 AM - 6 AM EST. "
        "HR portal will be unavailable during this time. Please plan accordingly.",
        "IT Notice","#FEF3C7",12));

    m_feedLayout->addWidget(buildPostCard(4,"JD","John Doe","Engineering","2 days ago",
        "🚀 Our team just shipped the new employee self-service portal! Employees can now "
        "update their profiles, request leaves, and view payslips all in one place.",
        "Update","#EDE9FE",31,true));

    m_feedLayout->addStretch();
    feedSideLayout->addWidget(m_feedContainer);

    // Right: announcements panel
    auto *rightSide = new QWidget(container);
    rightSide->setFixedWidth(280);
    auto *rightLayout = new QVBoxLayout(rightSide);
    rightLayout->setContentsMargins(0,0,0,0);
    rightLayout->setSpacing(12);

    auto *annTitle = new QLabel("📢  Announcements", rightSide);
    annTitle->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
    rightLayout->addWidget(annTitle);

    rightLayout->addWidget(buildAnnouncement("🎊","Company Anniversary",
        "Celebrating 10 years of innovation! Join us for the anniversary party on March 30th.",
        "Mar 30, 2026","#EEF2FF"));
    rightLayout->addWidget(buildAnnouncement("⚕","Health Benefits Enrollment",
        "Open enrollment period for 2026 health benefits ends on March 31st.",
        "Mar 31, 2026","#F0FDF4"));
    rightLayout->addWidget(buildAnnouncement("🏆","Employee of the Month",
        "Congratulations to Jane Smith for outstanding performance in Q4 2025!",
        "Feb 2026","#FFF7ED"));

    rightLayout->addStretch();

    contentRow->addWidget(feedSide, 1);
    contentRow->addWidget(rightSide);
    layout->addLayout(contentRow);
}

QWidget *NewsFeedPage::buildPostCard(int id, const QString &authorInitials,
                                      const QString &authorName, const QString &role,
                                      const QString &time, const QString &content,
                                      const QString &tag, const QString &tagColor,
                                      int likes, bool liked)
{
    auto *card = new QFrame(this);
    card->setObjectName("postCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18,16,18,16);
    layout->setSpacing(10);

    // Author row
    auto *authorRow = new QHBoxLayout();
    auto *av = new QLabel(authorInitials, card);
    av->setFixedSize(38,38);
    av->setAlignment(Qt::AlignCenter);
    av->setStyleSheet("background:#2563EB;border-radius:19px;color:white;"
                      "font-size:13px;font-weight:bold;");
    auto *nameCol = new QVBoxLayout();
    nameCol->setSpacing(1);
    auto *nLbl = new QLabel(authorName, card);
    nLbl->setStyleSheet("font-size:13px;font-weight:bold;color:#1E293B;");
    auto *rLbl = new QLabel(role + " · " + time, card);
    rLbl->setStyleSheet("font-size:11px;color:#94A3B8;");
    nameCol->addWidget(nLbl); nameCol->addWidget(rLbl);

    auto *badge = new QLabel(tag, card);
    badge->setStyleSheet(QString("background:%1;color:#1E40AF;border-radius:10px;"
                                 "padding:2px 10px;font-size:11px;font-weight:bold;").arg(tagColor));
    badge->setAlignment(Qt::AlignCenter);
    badge->setFixedHeight(22);

    authorRow->addWidget(av);
    authorRow->addLayout(nameCol);
    authorRow->addStretch();
    authorRow->addWidget(badge);
    layout->addLayout(authorRow);

    // Content
    auto *contentLbl = new QLabel(content, card);
    contentLbl->setWordWrap(true);
    contentLbl->setStyleSheet("font-size:13px;color:#334155;line-height:1.5;");
    layout->addWidget(contentLbl);

    // Actions row
    auto *sep = new QFrame(card);
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("color:#F1F5F9;");
    layout->addWidget(sep);

    auto *actRow = new QHBoxLayout();
    auto *likeBtn = new QPushButton(
        (liked ? "❤ " : "🤍 ") + QString::number(likes) + " Likes", card);
    likeBtn->setStyleSheet(liked ?
        "color:#DC2626;border:none;background:transparent;font-size:12px;" :
        "color:#64748B;border:none;background:transparent;font-size:12px;");
    likeBtn->setCursor(Qt::PointingHandCursor);
    int pid = id;
    connect(likeBtn, &QPushButton::clicked, this, [this,pid](){ onLike(pid); });

    auto *commentBtn = new QPushButton("💬 Comment", card);
    commentBtn->setStyleSheet("color:#64748B;border:none;background:transparent;font-size:12px;");
    commentBtn->setCursor(Qt::PointingHandCursor);

    auto *shareBtn = new QPushButton("↗ Share", card);
    shareBtn->setStyleSheet("color:#64748B;border:none;background:transparent;font-size:12px;");
    shareBtn->setCursor(Qt::PointingHandCursor);

    actRow->addWidget(likeBtn);
    actRow->addSpacing(12);
    actRow->addWidget(commentBtn);
    actRow->addSpacing(12);
    actRow->addWidget(shareBtn);
    actRow->addStretch();
    layout->addLayout(actRow);

    card->setStyleSheet("QFrame#postCard{background:white;border:1px solid #E8ECF2;border-radius:12px;}");
    return card;
}

QWidget *NewsFeedPage::buildAnnouncement(const QString &icon, const QString &title,
                                          const QString &content, const QString &date,
                                          const QString &bg)
{
    auto *card = new QFrame(this);
    card->setObjectName("annCard");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(14,12,14,12);
    layout->setSpacing(6);

    auto *topRow = new QHBoxLayout();
    auto *icLbl = new QLabel(icon, card); icLbl->setStyleSheet("font-size:18px;");
    auto *tLbl  = new QLabel(title, card);
    tLbl->setStyleSheet("font-size:12px;font-weight:bold;color:#1E293B;");
    topRow->addWidget(icLbl); topRow->addWidget(tLbl); topRow->addStretch();
    layout->addLayout(topRow);

    auto *cLbl = new QLabel(content, card);
    cLbl->setWordWrap(true);
    cLbl->setStyleSheet("font-size:11px;color:#475569;");
    layout->addWidget(cLbl);

    auto *dateLbl = new QLabel("📅 " + date, card);
    dateLbl->setStyleSheet("font-size:10px;color:#94A3B8;");
    layout->addWidget(dateLbl);

    card->setStyleSheet(QString("QFrame#annCard{background:%1;border:1px solid #E8ECF2;border-radius:10px;}").arg(bg));
    return card;
}

void NewsFeedPage::onPost()
{
    QString text = m_postEdit->toPlainText().trimmed();
    if (text.isEmpty()) return;

    auto *newPost = buildPostCard(99,"JD","John Doe","Employee","Just now",
                                  text,"Update","#EDE9FE",0);
    m_feedLayout->insertWidget(0, newPost);
    m_postEdit->clear();
}

void NewsFeedPage::onLike(int id) { Q_UNUSED(id) }
