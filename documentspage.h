#ifndef DOCUMENTSPAGE_H
#define DOCUMENTSPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDialog>
#include <QScrollArea>

class DocumentsPage : public QWidget
{
    Q_OBJECT
public:
    explicit DocumentsPage(QWidget *parent = nullptr);

private slots:
    void onUpload();
    void onSearch(const QString &text);
    void onFilterCategory(const QString &cat);

private:
    void setupUi();
    void populateTable();
    void applyFilter(const QString &search, const QString &cat);

    QTableWidget *m_table;
    QLineEdit    *m_searchEdit;
    QComboBox    *m_catFilter;

    struct Document {
        QString icon, name, category, size, uploadedBy, date, status;
    };
    QVector<Document> m_docs;
};

#endif // DOCUMENTSPAGE_H
