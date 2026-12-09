/*
 * This file is part of PokePlusUi, the shared look of the Poke*Plus apps.
 * Colour tokens (palette A · Ember, Docs/Design/DESIGN-SPEC.md §2) and the theme switch.
 */

#ifndef POKEPLUSUI_PALETTE_HPP
#define POKEPLUSUI_PALETTE_HPP

#include <QColor>
#include <QObject>
#include <QPalette>
#include <QString>

class QLabel;
class QWidget;

namespace PokePlus
{
    // One theme's tokens. Widgets read colours from here or from the QPalette roles it sets, never fixed values.
    struct Palette
    {
        QColor ground; // Window background
        QColor surface; // Fields, lists, cards, secondary buttons
        QColor alt; // Alternate table rows
        QColor chrome; // Header row and status bar
        QColor border; // 1 px borders, separators
        QColor text;
        QColor muted; // Subtitles, notes, status text
        QColor accent; // Primary button, selection, links, selected tab line
        QColor onAccent; // Text on the accent
        QColor second; // Icons' details, rare emphasis (never body text in dark)
        QColor ok; // Pill fills (white text)
        QColor warn;
        QColor fail;
        QColor okText; // The same states as text on ground / surface
        QColor warnText;
        QColor failText;
        bool isDark = false;

        static Palette light();
        static Palette dark();
        // The palette applyTheme() last set (light before the first call).
        static const Palette &current();

        // Window, Base, Text, Highlight, Link… set from the tokens.
        QPalette toQPalette() const;
    };

    // Emits changed() after applyTheme() set a palette; the components restyle on it.
    class ThemeNotifier : public QObject
    {
        Q_OBJECT
    signals:
        void changed();
    };
    ThemeNotifier *themeNotifier();

    // "auto" (or anything else), "dark", "light": the values the apps save in their settings.
    // Installs PokePlus::Style (Fusion) if the app runs another style. Sets QStyleHints::setColorScheme (title bars, native dialogs),
    // resolves Automatic from the system, then sets the Ember palette for that scheme on the whole app and refreshes stylesheets and links.
    // In "auto" it follows the system when it switches.
    void applyTheme(const QString &theme);
    QString currentTheme();
    bool isDark();

    // After a palette change: stylesheets using palette(...) and rich-text labels (links) are resolved again.
    // applyTheme() does it for every window already.
    void refreshStyles(QWidget *root);
    // Parses a rich-text label again, so its links take the current accent.
    void reparseLabel(QLabel *label);

    // State colours as text, readable on ground and surface in both themes.
    QColor okColor();
    QColor failColor();
    QColor warnColor();

    // WCAG contrast ratio between two opaque colours (1 to 21).
    double contrast(const QColor &a, const QColor &b);
}

#endif
