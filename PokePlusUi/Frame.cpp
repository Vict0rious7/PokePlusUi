/*
 * This file is part of PokePlusUi.
 */

#include "Frame.hpp"
#include "Palette.hpp"
#include "Widgets.hpp"
#include <QAction>
#include <QCoreApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QTabBar>
#include <QVBoxLayout>

namespace PokePlus
{
    Frame::Frame(QWidget *parent) :
        QWidget(parent),
        top_(new QWidget),
        icon_(new QLabel),
        title_(new QLabel),
        subtitle_(new QLabel),
        guide_(new QLabel),
        tabs_(new QTabBar),
        stack_(new QStackedWidget),
        statusBar_(new QWidget),
        status_(new QLabel),
        statusRow_(new QHBoxLayout(statusBar_)),
        settings_(new QPushButton(QCoreApplication::translate("PokePlus", "Settings…"))),
        settingsAction_(new QAction(QCoreApplication::translate("PokePlus", "Settings…"), this))
    {
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(0, 0, 0, 0);
        v->setSpacing(0);

        // Header row + tabs, one chrome band.
        top_->setObjectName(QStringLiteral("pokeplusTop"));
        top_->setAttribute(Qt::WA_StyledBackground);
        auto *topV = new QVBoxLayout(top_);
        topV->setContentsMargins(16, 12, 16, 0);
        topV->setSpacing(8);
        auto *header = new QHBoxLayout;
        header->setSpacing(12);
        icon_->setFixedSize(28, 28);
        icon_->hide();
        header->addWidget(icon_, 0, Qt::AlignTop);
        auto *texts = new QVBoxLayout;
        texts->setSpacing(1);
        title_->setFont(titleFont(title_->font()));
        title_->setTextFormat(Qt::PlainText);
        texts->addWidget(title_);
        QFont small = subtitle_->font();
        small.setPointSizeF(small.pointSizeF() * 0.92);
        subtitle_->setFont(small);
        subtitle_->setTextFormat(Qt::PlainText);
        subtitle_->setWordWrap(true);
        texts->addWidget(subtitle_);
        header->addLayout(texts, 1);
        guide_->setTextFormat(Qt::RichText);
        guide_->setOpenExternalLinks(true);
        guide_->setTextInteractionFlags(Qt::TextBrowserInteraction);
        guide_->setFocusPolicy(Qt::NoFocus); // else the window's first focus lands on it
        guide_->hide();
        header->addWidget(guide_, 0, Qt::AlignTop);
        topV->addLayout(header);

        tabs_->setObjectName(QStringLiteral("pokeplusTabs"));
        tabs_->setDrawBase(false);
        tabs_->setExpanding(false);
        tabs_->setDocumentMode(true);
        tabs_->setUsesScrollButtons(true);
        tabs_->hide();
        topV->addWidget(tabs_);
        v->addWidget(top_);

        v->addWidget(stack_, 1);

        statusBar_->setObjectName(QStringLiteral("pokeplusStatus"));
        statusBar_->setAttribute(Qt::WA_StyledBackground);
        statusRow_->setContentsMargins(16, 4, 8, 4);
        statusRow_->setSpacing(8);
        QFont statusFont = status_->font();
        statusFont.setPointSizeF(statusFont.pointSizeF() * 0.92);
        status_->setFont(statusFont);
        status_->setTextFormat(Qt::PlainText);
        statusRow_->addWidget(status_, 1);
        statusRow_->addWidget(settings_);
        v->addWidget(statusBar_);

        QKeySequence preferences(QKeySequence::Preferences);
        if (preferences.isEmpty())
        {
            preferences = QKeySequence(QStringLiteral("Ctrl+,"));
        }
        settingsAction_->setShortcut(preferences);
        settingsAction_->setShortcutContext(Qt::WindowShortcut);
        settingsAction_->setMenuRole(QAction::PreferencesRole);
        addAction(settingsAction_);
        connect(settingsAction_, &QAction::triggered, this, &Frame::settingsRequested);
        connect(settings_, &QPushButton::clicked, this, &Frame::settingsRequested);

        connect(tabs_, &QTabBar::currentChanged, this, [this](int index) {
            if (index < 0)
            {
                return;
            }
            stack_->setCurrentIndex(index);
            showHeader(index);
            emit currentChanged(index);
        });

        connect(themeNotifier(), &ThemeNotifier::changed, this, &Frame::restyle);
        restyle();
    }

    void Frame::setIcon(const QIcon &icon)
    {
        icon_->setPixmap(icon.pixmap(28, 28, QIcon::Normal));
        icon_->setVisible(!icon.isNull());
    }

    int Frame::addPage(QWidget *page, const QString &tab, const QString &title, const QString &subtitle, const QString &guideUrl)
    {
        pages_.append({ title, subtitle, guideUrl });
        stack_->addWidget(page);
        const int index = tabs_->addTab(tab);
        tabs_->setVisible(pages_.size() > 1);
        if (index == tabs_->currentIndex())
        {
            showHeader(index);
        }
        return index;
    }

    void Frame::setPageHeader(int index, const QString &title, const QString &subtitle)
    {
        if (index < 0 || index >= pages_.size())
        {
            return;
        }
        pages_[index].title = title;
        pages_[index].subtitle = subtitle;
        if (index == currentIndex())
        {
            showHeader(index);
        }
    }

    void Frame::setPageGuide(int index, const QString &url)
    {
        if (index < 0 || index >= pages_.size())
        {
            return;
        }
        pages_[index].guideUrl = url;
        if (index == currentIndex())
        {
            showHeader(index);
        }
    }

    int Frame::count() const
    {
        return pages_.size();
    }

    QWidget *Frame::page(int index) const
    {
        return stack_->widget(index);
    }

    int Frame::currentIndex() const
    {
        return tabs_->currentIndex();
    }

    void Frame::setCurrentIndex(int index)
    {
        tabs_->setCurrentIndex(index);
    }

    void Frame::setStatus(const QString &text)
    {
        status_->setText(text);
    }

    void Frame::setStatus(const QStringList &parts)
    {
        status_->setText(parts.join(QStringLiteral(" · ")));
    }

    QString Frame::status() const
    {
        return status_->text();
    }

    void Frame::addStatusWidget(QWidget *widget)
    {
        statusRow_->insertWidget(statusRow_->indexOf(settings_), widget);
    }

    QAction *Frame::settingsAction() const
    {
        return settingsAction_;
    }

    QTabBar *Frame::tabBar() const
    {
        return tabs_;
    }

    QLabel *Frame::titleLabel() const
    {
        return title_;
    }

    QLabel *Frame::subtitleLabel() const
    {
        return subtitle_;
    }

    void Frame::showHeader(int index)
    {
        const PageInfo &info = pages_.at(index);
        title_->setText(info.title);
        subtitle_->setText(info.subtitle);
        subtitle_->setVisible(!info.subtitle.isEmpty());
        if (info.guideUrl.isEmpty())
        {
            guide_->hide();
        }
        else
        {
            guide_->setText(QStringLiteral("<a href=\"%1\" style=\"text-decoration: none;\">%2 ↗</a>")
                                .arg(info.guideUrl.toHtmlEscaped(), QCoreApplication::translate("PokePlus", "Guide").toHtmlEscaped()));
            guide_->setToolTip(info.guideUrl);
            guide_->show();
        }
    }

    void Frame::restyle()
    {
        const Palette &p = Palette::current();
        setSheet(top_,
                 QStringLiteral("QWidget#pokeplusTop { background: %1; border-bottom: 1px solid %2; }").arg(hex(p.chrome), hex(p.border)));
        setSheet(statusBar_,
                 QStringLiteral("QWidget#pokeplusStatus { background: %1; border-top: 1px solid %2; }").arg(hex(p.chrome), hex(p.border)));
        setSheet(subtitle_, QStringLiteral("color: %1;").arg(hex(p.muted)));
        setSheet(status_, QStringLiteral("color: %1;").arg(hex(p.muted)));
        setSheet(tabs_,
                 QStringLiteral("QTabBar { background: transparent; }"
                                "QTabBar::tab { background: transparent; border: none; border-bottom: 2px solid transparent;"
                                " color: %1; padding: 6px 2px 6px 2px; margin-right: 22px; }"
                                "QTabBar::tab:selected { color: %2; border-bottom: 2px solid %3; }"
                                "QTabBar::tab:hover:!selected { color: %2; }")
                     .arg(hex(p.muted), hex(p.text), hex(p.accent)));
        // Rich-text link colours are resolved when the text is set.
        reparseLabel(guide_);
    }
}
