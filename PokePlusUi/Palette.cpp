/*
 * This file is part of PokePlusUi.
 */

#include "Palette.hpp"
#include "Style.hpp"
#include <QApplication>
#include <QLabel>
#include <QStyleHints>
#include <QWidget>
#include <cmath>

namespace PokePlus
{
    namespace
    {
        Palette current_ = Palette::light();
        QString theme_ = QStringLiteral("auto");
        bool following_ = false;
        bool applying_ = false;

        double channel(double c)
        {
            return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
        }

        double luminance(const QColor &c)
        {
            return 0.2126 * channel(c.redF()) + 0.7152 * channel(c.greenF()) + 0.0722 * channel(c.blueF());
        }

        // a over b, t of a.
        QColor mix(const QColor &a, const QColor &b, double t)
        {
            return QColor::fromRgbF(a.redF() * t + b.redF() * (1 - t), a.greenF() * t + b.greenF() * (1 - t),
                                    a.blueF() * t + b.blueF() * (1 - t));
        }
    }

    Palette Palette::light()
    {
        Palette p;
        p.ground = QColor(0xFBFAF8);
        p.surface = QColor(0xFFFFFF);
        p.alt = QColor(0xF6F4F1);
        p.chrome = QColor(0xF3F1EE);
        p.border = QColor(0xE4E2DE);
        p.text = QColor(0x1D1D1F);
        p.muted = QColor(0x5F5F66);
        p.accent = QColor(0xC2410C);
        p.onAccent = QColor(0xFFFFFF);
        p.second = QColor(0x1B1464);
        p.ok = QColor(0x1B7A43);
        p.warn = QColor(0xB45309);
        p.fail = QColor(0xC62828);
        p.okText = p.ok;
        p.warnText = p.warn;
        p.failText = p.fail;
        p.isDark = false;
        return p;
    }

    Palette Palette::dark()
    {
        Palette p;
        p.ground = QColor(0x17171A);
        p.surface = QColor(0x222226);
        p.alt = QColor(0x26262B);
        p.chrome = QColor(0x1D1D21);
        p.border = QColor(0x34343A);
        p.text = QColor(0xECECEF);
        p.muted = QColor(0xA3A3AB);
        p.accent = QColor(0xFB8A4C);
        p.onAccent = QColor(0x17171A);
        p.second = QColor(0xA5B4FC);
        p.ok = QColor(0x1B7A43);
        p.warn = QColor(0xB45309);
        p.fail = QColor(0xC62828);
        p.okText = QColor(0x6CD07A);
        p.warnText = QColor(0xF0B44C);
        p.failText = QColor(0xFF7B72);
        p.isDark = true;
        return p;
    }

    ThemeNotifier *themeNotifier()
    {
        static ThemeNotifier notifier;
        return &notifier;
    }

    const Palette &Palette::current()
    {
        return current_;
    }

    QPalette Palette::toQPalette() const
    {
        QPalette p;
        p.setColor(QPalette::Window, ground);
        p.setColor(QPalette::WindowText, text);
        p.setColor(QPalette::Base, surface);
        p.setColor(QPalette::AlternateBase, alt);
        p.setColor(QPalette::Text, text);
        p.setColor(QPalette::Button, surface);
        p.setColor(QPalette::ButtonText, text);
        p.setColor(QPalette::PlaceholderText, muted);
        p.setColor(QPalette::ToolTipBase, surface);
        p.setColor(QPalette::ToolTipText, text);
        p.setColor(QPalette::BrightText, onAccent);
        p.setColor(QPalette::Highlight, accent);
        p.setColor(QPalette::HighlightedText, onAccent);
        p.setColor(QPalette::Link, accent);
        p.setColor(QPalette::LinkVisited, accent);
        p.setColor(QPalette::Accent, accent);
        // Fusion's bevels and outlines.
        p.setColor(QPalette::Mid, border);
        p.setColor(QPalette::Light, isDark ? surface.lighter(130) : surface);
        p.setColor(QPalette::Midlight, isDark ? surface.lighter(115) : alt);
        p.setColor(QPalette::Dark, isDark ? ground.darker(130) : border.darker(130));
        p.setColor(QPalette::Shadow, isDark ? QColor(Qt::black) : border.darker(200));
        const QColor disabled = mix(text, ground, 0.45);
        for (auto role : { QPalette::WindowText, QPalette::Text, QPalette::ButtonText })
        {
            p.setColor(QPalette::Disabled, role, disabled);
        }
        p.setColor(QPalette::Disabled, QPalette::Highlight, mix(accent, ground, 0.5));
        return p;
    }

    void applyTheme(const QString &theme)
    {
        if (applying_)
        {
            return;
        }
        applying_ = true;
        theme_ = theme == QLatin1String("dark") || theme == QLatin1String("light") ? theme : QStringLiteral("auto");

        auto *hints = QGuiApplication::styleHints();
        if (theme_ == QLatin1String("dark"))
        {
            hints->setColorScheme(Qt::ColorScheme::Dark);
        }
        else if (theme_ == QLatin1String("light"))
        {
            hints->setColorScheme(Qt::ColorScheme::Light);
        }
        else
        {
            hints->unsetColorScheme();
        }

        // Resolved here, not read back from the hints: some platforms (offscreen, some Linux desktops) can't switch.
        const bool dark
            = theme_ == QLatin1String("dark") || (theme_ == QLatin1String("auto") && hints->colorScheme() == Qt::ColorScheme::Dark);
        current_ = dark ? Palette::dark() : Palette::light();
        if (!qobject_cast<Style *>(QApplication::style()))
        {
            QApplication::setStyle(new Style);
        }
        QApplication::setPalette(current_.toQPalette());
        emit themeNotifier() -> changed();
        for (QWidget *w : QApplication::topLevelWidgets())
        {
            refreshStyles(w);
        }

        if (!following_)
        {
            following_ = true;
            QObject::connect(hints, &QStyleHints::colorSchemeChanged, qApp, [] {
                if (theme_ == QLatin1String("auto"))
                {
                    applyTheme(theme_);
                }
            });
        }
        applying_ = false;
    }

    QString currentTheme()
    {
        return theme_;
    }

    bool isDark()
    {
        return current_.isDark;
    }

    void refreshStyles(QWidget *root)
    {
        auto refresh = [](QWidget *w) {
            if (!w->styleSheet().isEmpty())
            {
                w->setStyleSheet(w->styleSheet());
            }
            if (auto *l = qobject_cast<QLabel *>(w); l && l->textFormat() != Qt::PlainText)
            {
                reparseLabel(l);
            }
        };
        refresh(root);
        for (QWidget *w : root->findChildren<QWidget *>())
        {
            refresh(w);
        }
    }

    void reparseLabel(QLabel *label)
    {
        // QLabel::setText() ignores the same text, and link colours are fixed when the HTML is parsed.
        const QString text = label->text();
        if (text.isEmpty())
        {
            return; // a pixmap label: clear() would drop the pixmap
        }
        label->clear();
        label->setText(text);
    }

    QColor okColor()
    {
        return current_.okText;
    }

    QColor failColor()
    {
        return current_.failText;
    }

    QColor warnColor()
    {
        return current_.warnText;
    }

    double contrast(const QColor &a, const QColor &b)
    {
        double la = luminance(a), lb = luminance(b);
        if (la < lb)
        {
            std::swap(la, lb);
        }
        return (la + 0.05) / (lb + 0.05);
    }
}
