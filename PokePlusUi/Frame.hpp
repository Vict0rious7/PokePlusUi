/*
 * This file is part of PokePlusUi, the shared look of the Poke*Plus apps.
 * The frame of every main window (Docs/Design/DESIGN-SPEC.md §4): header row (icon, title, one grey line, Guide ↗),
 * tabs with a 2 px accent line under the selected one, the pages, a status bar with "Settings…" at the right.
 */

#ifndef POKEPLUSUI_FRAME_HPP
#define POKEPLUSUI_FRAME_HPP

#include <QIcon>
#include <QStringList>
#include <QWidget>

class QAction;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QStackedWidget;
class QTabBar;

namespace PokePlus
{
    // Used as the main window's central widget: mainWindow->setCentralWidget(frame).
    class Frame : public QWidget
    {
        Q_OBJECT
    public:
        explicit Frame(QWidget *parent = nullptr);

        void setIcon(const QIcon &icon);
        // The header shows the selected page's title, subtitle and Guide link. A frame with one page hides its tabs.
        int addPage(QWidget *page, const QString &tab, const QString &title, const QString &subtitle = { }, const QString &guideUrl = { });
        void setPageHeader(int index, const QString &title, const QString &subtitle);
        void setPageGuide(int index, const QString &url);
        int count() const;
        QWidget *page(int index) const;
        int currentIndex() const;
        void setCurrentIndex(int index);

        // Status text, muted; parts are joined with " · ".
        void setStatus(const QString &text);
        void setStatus(const QStringList &parts);
        QString status() const;
        // A widget (a Pill…) in the status bar, left of "Settings…".
        void addStatusWidget(QWidget *widget);

        // "Settings…" with ⌘, (Ctrl+, elsewhere) and the Preferences menu role: add it to the app's menu bar to get
        // the macOS app-menu entry. Triggering it, or the status bar button, emits settingsRequested().
        QAction *settingsAction() const;
        QTabBar *tabBar() const;
        QLabel *titleLabel() const;
        QLabel *subtitleLabel() const;

    signals:
        void currentChanged(int index);
        void settingsRequested();

    private:
        struct PageInfo
        {
            QString title;
            QString subtitle;
            QString guideUrl;
        };

        void restyle();
        void showHeader(int index);

        QList<PageInfo> pages_;
        QWidget *top_;
        QLabel *icon_;
        QLabel *title_;
        QLabel *subtitle_;
        QLabel *guide_;
        QTabBar *tabs_;
        QStackedWidget *stack_;
        QWidget *statusBar_;
        QLabel *status_;
        QHBoxLayout *statusRow_;
        QPushButton *settings_;
        QAction *settingsAction_;
    };
}

#endif
