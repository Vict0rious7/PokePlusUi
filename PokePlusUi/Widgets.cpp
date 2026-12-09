/*
 * This file is part of PokePlusUi.
 */

#include "Widgets.hpp"
#include "Palette.hpp"
#include <QApplication>
#include <QClipboard>
#include <QCoreApplication>
#include <QDragEnterEvent>
#include <QHBoxLayout>
#include <QMimeData>
#include <QToolButton>
#include <QVBoxLayout>

namespace PokePlus
{
    namespace
    {
        QColor stateFill(State state)
        {
            const Palette &p = Palette::current();
            switch (state)
            {
            case State::Ok:
                return p.ok;
            case State::Warn:
                return p.warn;
            case State::Fail:
                return p.fail;
            }
            return p.ok;
        }

        QColor stateText(State state)
        {
            const Palette &p = Palette::current();
            switch (state)
            {
            case State::Ok:
                return p.text;
            case State::Warn:
                return p.warnText;
            case State::Fail:
                return p.failText;
            }
            return p.text;
        }
    }

    QString hex(const QColor &color)
    {
        return color.name(QColor::HexRgb);
    }

    void setSheet(QWidget *widget, const QString &sheet)
    {
        if (widget->styleSheet() != sheet)
        {
            widget->setStyleSheet(sheet);
        }
    }

    // --- Text ---

    QFont titleFont(const QFont &base)
    {
        QFont f = base;
        f.setPointSizeF(f.pointSizeF() * 1.4);
        f.setBold(true);
        return f;
    }

    void addHeader(QVBoxLayout *layout, const QString &title, const QString &intro)
    {
        auto *t = new QLabel(title);
        t->setFont(titleFont(t->font()));
        layout->addWidget(t);
        if (!intro.isEmpty())
        {
            layout->addWidget(note(intro));
        }
    }

    QLabel *paragraph(const QString &text, QWidget *parent)
    {
        auto *l = new QLabel(text, parent);
        l->setWordWrap(true);
        l->setTextFormat(Qt::RichText);
        l->setOpenExternalLinks(true);
        l->setTextInteractionFlags(Qt::TextBrowserInteraction);
        return l;
    }

    QLabel *note(const QString &text, QWidget *parent)
    {
        auto *l = paragraph(text, parent);
        QFont f = l->font();
        f.setPointSizeF(f.pointSizeF() * 0.92);
        l->setFont(f);
        l->setStyleSheet(QStringLiteral("color: palette(placeholder-text);"));
        return l;
    }

    QFrame *line()
    {
        auto *f = new QFrame;
        f->setFrameShape(QFrame::HLine);
        f->setFrameShadow(QFrame::Plain);
        f->setStyleSheet(QStringLiteral("color: palette(mid);"));
        return f;
    }

    QLabel *link(const QString &url, const QString &text)
    {
        auto *l = new QLabel(QStringLiteral("<a href=\"%1\">%2</a>").arg(url.toHtmlEscaped(), text.toHtmlEscaped()));
        l->setTextFormat(Qt::RichText);
        l->setOpenExternalLinks(true);
        l->setTextInteractionFlags(Qt::TextBrowserInteraction);
        return l;
    }

    QLabel *guideLink(const QString &url, const QString &text)
    {
        const QString label = text.isEmpty() ? QCoreApplication::translate("PokePlus", "Guide") : text;
        auto *l = new QLabel(
            QStringLiteral("<a href=\"%1\" style=\"text-decoration: none;\">%2 ↗</a>").arg(url.toHtmlEscaped(), label.toHtmlEscaped()));
        l->setTextFormat(Qt::RichText);
        l->setOpenExternalLinks(true);
        l->setTextInteractionFlags(Qt::TextBrowserInteraction);
        l->setToolTip(url);
        return l;
    }

    void copyToClipboard(const QString &text)
    {
        QGuiApplication::clipboard()->setText(text);
    }

    QWidget *copyRow(QLabel *value, const QString &copyText)
    {
        auto *w = new QWidget;
        auto *h = new QHBoxLayout(w);
        h->setContentsMargins(0, 0, 0, 0);
        value->setTextInteractionFlags(Qt::TextSelectableByMouse);
        h->addWidget(value);
        auto *copy = new QPushButton(QCoreApplication::translate("PokePlus", "Copy"));
        copy->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QObject::connect(copy, &QPushButton::clicked, w, [value, copyText, copy] {
            copyToClipboard(copyText.isEmpty() ? value->text() : copyText);
            copy->setText(QCoreApplication::translate("PokePlus", "Copied"));
        });
        h->addWidget(copy);
        h->addStretch();
        return w;
    }

    // --- PrimaryButton ---

    PrimaryButton::PrimaryButton(const QString &text, QWidget *parent, bool onDialog) : QPushButton(text, parent), onDialog_(onDialog)
    {
        setCursor(Qt::PointingHandCursor);
        connect(themeNotifier(), &ThemeNotifier::changed, this, &PrimaryButton::restyle);
        restyle();
    }

    void PrimaryButton::restyle()
    {
        const Palette &p = Palette::current();
        const QColor hover = p.isDark ? p.accent.lighter(110) : p.accent.darker(110);
        const QColor pressed = p.isDark ? p.accent.lighter(122) : p.accent.darker(122);
        setSheet(this,
                 QStringLiteral("QPushButton { background: %1; color: %2; font-weight: bold; border: none; border-radius: 6px;"
                                " min-height: %3px; padding: 0 14px; }"
                                "QPushButton:hover { background: %4; }"
                                "QPushButton:pressed { background: %5; }"
                                "QPushButton:focus { border: 1px solid %6; }"
                                "QPushButton:disabled { background: %7; color: %8; }")
                     .arg(hex(p.accent), hex(p.onAccent), QString::number(onDialog_ ? 32 : 28), hex(hover), hex(pressed), hex(p.text),
                          hex(p.border), hex(p.muted)));
    }

    // --- Card ---

    Card::Card(QWidget *parent) : QFrame(parent), body_(new QVBoxLayout(this))
    {
        setObjectName(QStringLiteral("pokeplusCard"));
        body_->setContentsMargins(14, 12, 14, 12);
        body_->setSpacing(6);
        connect(themeNotifier(), &ThemeNotifier::changed, this, &Card::restyle);
        restyle();
    }

    QVBoxLayout *Card::body() const
    {
        return body_;
    }

    void Card::restyle()
    {
        const Palette &p = Palette::current();
        setSheet(this,
                 QStringLiteral("QFrame#pokeplusCard { background: %1; border: 1px solid %2; border-radius: 8px; }")
                     .arg(hex(p.surface), hex(p.border)));
    }

    // --- Pill ---

    Pill::Pill(State state, const QString &text, QWidget *parent) : QLabel(text, parent), state_(state)
    {
        QFont f = font();
        f.setPointSizeF(f.pointSizeF() * 0.92);
        f.setBold(true);
        setFont(f);
        setTextFormat(Qt::PlainText);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        connect(themeNotifier(), &ThemeNotifier::changed, this, &Pill::restyle);
        restyle();
    }

    void Pill::setState(State state, const QString &text)
    {
        state_ = state;
        setText(text);
        restyle();
    }

    State Pill::state() const
    {
        return state_;
    }

    void Pill::changeEvent(QEvent *event)
    {
        QLabel::changeEvent(event);
        if (event->type() == QEvent::FontChange)
        {
            restyle();
        }
    }

    void Pill::restyle()
    {
        const int radius = (fontMetrics().height() + 4) / 2;
        // White on every state, in both themes (spec §2: 5.0–5.6:1).
        setSheet(this,
                 QStringLiteral("QLabel { background: %1; color: #FFFFFF; border-radius: %2px; padding: 2px 10px; }")
                     .arg(hex(stateFill(state_)), QString::number(radius)));
    }

    // --- Details ---

    Details::Details(QWidget *parent) :
        QWidget(parent), status_(new QLabel), toggle_(new QToolButton), panel_(new QWidget), body_(new QVBoxLayout(panel_))
    {
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(0, 0, 0, 0);
        v->setSpacing(6);
        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 0, 0, 0);
        status_->setWordWrap(true);
        status_->setTextInteractionFlags(Qt::TextSelectableByMouse);
        row->addWidget(status_, 1);
        toggle_->setCheckable(true);
        toggle_->setAutoRaise(true);
        toggle_->setCursor(Qt::PointingHandCursor);
        row->addWidget(toggle_, 0, Qt::AlignTop);
        v->addLayout(row);
        body_->setContentsMargins(0, 0, 0, 0);
        v->addWidget(panel_);
        connect(toggle_, &QToolButton::clicked, this, [this](bool checked) {
            openedByPlayer_ = checked;
            setOpen(checked);
        });
        setOpen(false);
        connect(themeNotifier(), &ThemeNotifier::changed, this, &Details::restyle);
        restyle();
    }

    void Details::setStatus(const QString &text, State state)
    {
        status_->setText(text);
        state_ = state;
        if (state != State::Ok)
        {
            setOpen(true);
        }
        else if (!openedByPlayer_)
        {
            setOpen(false);
        }
        restyle();
    }

    QVBoxLayout *Details::body() const
    {
        return body_;
    }

    bool Details::isOpen() const
    {
        return !panel_->isHidden();
    }

    void Details::setOpen(bool open)
    {
        panel_->setVisible(open);
        toggle_->setChecked(open);
        toggle_->setText(open ? QCoreApplication::translate("PokePlus", "Hide details")
                              : QCoreApplication::translate("PokePlus", "Details"));
    }

    QLabel *Details::statusLabel() const
    {
        return status_;
    }

    void Details::restyle()
    {
        const Palette &p = Palette::current();
        setSheet(status_, QStringLiteral("color: %1;").arg(hex(stateText(state_))));
        setSheet(toggle_,
                 QStringLiteral("QToolButton { color: %1; border: none; padding: 0 2px; background: transparent; }"
                                "QToolButton:hover { text-decoration: underline; }")
                     .arg(hex(p.accent)));
    }

    // --- DropZone ---

    DropZone::DropZone(const QString &text, QWidget *parent) : QFrame(parent), label_(new QLabel(text))
    {
        setAcceptDrops(true);
        setObjectName(QStringLiteral("pokeplusDropZone"));
        setMinimumHeight(70);
        auto *l = new QVBoxLayout(this);
        label_->setAlignment(Qt::AlignCenter);
        label_->setWordWrap(true);
        l->addWidget(label_);
        connect(themeNotifier(), &ThemeNotifier::changed, this, [this] { setHover(hover_); });
        setHover(false);
    }

    void DropZone::setText(const QString &text)
    {
        label_->setText(text);
    }

    void DropZone::setHover(bool hover)
    {
        hover_ = hover;
        const Palette &p = Palette::current();
        setSheet(this,
                 QStringLiteral("QFrame#pokeplusDropZone { border: 2px dashed %1; border-radius: 8px; }")
                     .arg(hex(hover ? p.accent : p.border.darker(p.isDark ? 70 : 115))));
    }

    void DropZone::dragEnterEvent(QDragEnterEvent *event)
    {
        if (event->mimeData()->hasUrls())
        {
            event->acceptProposedAction();
            setHover(true);
        }
    }

    void DropZone::dragLeaveEvent(QDragLeaveEvent *)
    {
        setHover(false);
    }

    void DropZone::dropEvent(QDropEvent *event)
    {
        setHover(false);
        QStringList paths;
        for (const QUrl &u : event->mimeData()->urls())
        {
            if (u.isLocalFile())
            {
                paths << u.toLocalFile();
            }
        }
        if (!paths.isEmpty())
        {
            event->acceptProposedAction();
            emit dropped(paths);
        }
    }
}
