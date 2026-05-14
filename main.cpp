#include <QApplication>
#include <QFont>
#include <QFontDatabase>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // ── Global application font ──
    QFont font("Segoe UI", 10);
    font.setHintingPreference(QFont::PreferFullHinting);
    app.setFont(font);

    // ── Global stylesheet tweaks ──
    app.setStyleSheet(R"(
        QScrollBar:vertical {
            background: #F1F5F9;
            width: 6px;
            border-radius: 3px;
        }
        QScrollBar::handle:vertical {
            background: #CBD5E0;
            border-radius: 3px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: #94A3B8;
        }
        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar:horizontal {
            background: #F1F5F9;
            height: 6px;
            border-radius: 3px;
        }
        QScrollBar::handle:horizontal {
            background: #CBD5E0;
            border-radius: 3px;
            min-width: 30px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #94A3B8;
        }
        QScrollBar::add-line:horizontal,
        QScrollBar::sub-line:horizontal {
            width: 0px;
        }
        QToolTip {
            background: #1E293B;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 4px 8px;
            font-size: 12px;
        }
    )");

    MainWindow w;
    w.show();
    return app.exec();
}
