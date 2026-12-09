/*
 * This file is part of PokePlusUi.
 * Palette contrast (every pair the spec relies on, ≥ 4.5:1 in both themes), theme switching, components.
 */

#include <PokePlusUi/PokePlusUi.hpp>
#include <QApplication>
#include <QFormLayout>
#include <QLabel>
#include <QProxyStyle>
#include <QPushButton>
#include <QSignalSpy>
#include <QStyleHints>
#include <QTabBar>
#include <QTest>
#include <QToolButton>

using namespace PokePlus;

class PokePlusUiTest : public QObject
{
    Q_OBJECT

private slots:
    void init()
    {
        applyTheme(QStringLiteral("light"));
    }

    void spec_tokens()
    {
        // DESIGN-SPEC.md §2, copied by hand: a typo in Palette.cpp shows here.
        const Palette l = Palette::light(), d = Palette::dark();
        QCOMPARE(l.ground, QColor("#FBFAF8"));
        QCOMPARE(l.accent, QColor("#C2410C"));
        QCOMPARE(l.muted, QColor("#5F5F66"));
        QCOMPARE(l.chrome, QColor("#F3F1EE"));
        QCOMPARE(d.ground, QColor("#17171A"));
        QCOMPARE(d.surface, QColor("#222226"));
        QCOMPARE(d.accent, QColor("#FB8A4C"));
        QCOMPARE(d.onAccent, QColor("#17171A"));
        QCOMPARE(d.second, QColor("#A5B4FC"));
        QCOMPARE(d.ok, l.ok);
    }

    void contrast_data()
    {
        QTest::addColumn<QColor>("fore");
        QTest::addColumn<QColor>("back");
        for (const Palette &p : { Palette::light(), Palette::dark() })
        {
            const char *t = p.isDark ? "dark" : "light";
            auto row = [t](const char *name, const QColor &fore, const QColor &back) { QTest::addRow("%s: %s", t, name) << fore << back; };
            for (const auto &[name, back] :
                 { std::pair { "ground", p.ground }, { "surface", p.surface }, { "alt", p.alt }, { "chrome", p.chrome } })
            {
                row(qPrintable(QStringLiteral("text on %1").arg(name)), p.text, back);
                row(qPrintable(QStringLiteral("muted on %1").arg(name)), p.muted, back);
                row(qPrintable(QStringLiteral("accent on %1 (links, Guide ↗, tab text)").arg(name)), p.accent, back);
            }
            row("onAccent on accent (primary button, selection)", p.onAccent, p.accent);
            row("onAccent on hover", p.onAccent, p.isDark ? p.accent.lighter(110) : p.accent.darker(110));
            row("onAccent on pressed", p.onAccent, p.isDark ? p.accent.lighter(122) : p.accent.darker(122));
            row("white on ok pill", Qt::white, p.ok);
            row("white on warn pill", Qt::white, p.warn);
            row("white on fail pill", Qt::white, p.fail);
            for (const auto &[name, back] : { std::pair { "ground", p.ground }, { "surface", p.surface } })
            {
                row(qPrintable(QStringLiteral("ok text on %1").arg(name)), p.okText, back);
                row(qPrintable(QStringLiteral("warn text on %1").arg(name)), p.warnText, back);
                row(qPrintable(QStringLiteral("fail text on %1").arg(name)), p.failText, back);
                row(qPrintable(QStringLiteral("second on %1").arg(name)), p.second, back);
            }
        }
    }

    void contrast()
    {
        QFETCH(QColor, fore);
        QFETCH(QColor, back);
        const double ratio = PokePlus::contrast(fore, back);
        if (ratio < 4.5)
        {
            QFAIL(qPrintable(QStringLiteral("%1 on %2: %3:1").arg(fore.name(), back.name()).arg(ratio, 0, 'f', 2)));
        }
    }

    void contrast_formula()
    {
        // Spec §2, measured 2026-12-09.
        QCOMPARE(qRound(PokePlus::contrast(Qt::white, QColor("#C2410C")) * 100), 518);
        QCOMPARE(qRound(PokePlus::contrast(QColor("#C2410C"), QColor("#FBFAF8")) * 100), 496);
        QCOMPARE(qRound(PokePlus::contrast(QColor("#FB8A4C"), QColor("#17171A")) * 100), 753);
        QVERIFY(PokePlus::contrast(Qt::white, QColor("#F15A24")) < 4.5); // brand orange: icons only
    }

    void theme_switching()
    {
        applyTheme(QStringLiteral("dark"));
        QVERIFY(isDark());
        QCOMPARE(currentTheme(), QStringLiteral("dark"));
        QCOMPARE(QApplication::palette().color(QPalette::Window), Palette::dark().ground);
        QCOMPARE(QApplication::palette().color(QPalette::Highlight), Palette::dark().accent);
        QCOMPARE(QApplication::palette().color(QPalette::HighlightedText), Palette::dark().onAccent);
        QCOMPARE(QApplication::palette().color(QPalette::Link), Palette::dark().accent);
        QCOMPARE(QApplication::palette().color(QPalette::PlaceholderText), Palette::dark().muted);
        QCOMPARE(Palette::current().accent, Palette::dark().accent);
        QCOMPARE(okColor(), Palette::dark().okText);

        applyTheme(QStringLiteral("light"));
        QVERIFY(!isDark());
        QCOMPARE(QApplication::palette().color(QPalette::Window), Palette::light().ground);
        QCOMPARE(QApplication::palette().color(QPalette::Base), Palette::light().surface);
        QCOMPARE(QApplication::palette().color(QPalette::AlternateBase), Palette::light().alt);
        QCOMPARE(QApplication::palette().color(QPalette::Mid), Palette::light().border);
        QCOMPARE(failColor(), Palette::light().fail);

        // Automatic follows the platform; offscreen reports no scheme → light. Unknown values count as Automatic.
        applyTheme(QStringLiteral("whatever"));
        QCOMPARE(currentTheme(), QStringLiteral("auto"));
        QCOMPARE(isDark(), QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    }

    void components_follow_theme()
    {
        PrimaryButton button(QStringLiteral("Activate event"));
        Card card;
        Pill pill(State::Warn, QStringLiteral("Check"));
        Frame frame;
        QVERIFY(button.styleSheet().contains(Palette::light().accent.name()));
        QVERIFY(card.styleSheet().contains(Palette::light().surface.name()));
        QVERIFY(pill.styleSheet().contains(Palette::light().warn.name()));

        applyTheme(QStringLiteral("dark"));
        QVERIFY(button.styleSheet().contains(Palette::dark().accent.name()));
        QVERIFY(button.styleSheet().contains(Palette::dark().onAccent.name()));
        QVERIFY(card.styleSheet().contains(Palette::dark().surface.name()));
        QVERIFY(frame.tabBar()->styleSheet().contains(Palette::dark().accent.name()));
        QVERIFY(frame.subtitleLabel()->styleSheet().contains(Palette::dark().muted.name()));

        pill.setState(State::Fail, QStringLiteral("Broken"));
        QVERIFY(pill.styleSheet().contains(Palette::dark().fail.name()));
        QCOMPARE(pill.state(), State::Fail);
    }

    void frame_header_follows_tab()
    {
        Frame frame;
        frame.addPage(new QWidget, QStringLiteral("Events"), QStringLiteral("Events"), QStringLiteral("Pick an event."));
        QVERIFY(frame.tabBar()->isHidden()); // one page: no tabs
        frame.addPage(new QWidget, QStringLiteral("Live"), QStringLiteral("Live"), QString(), QStringLiteral("https://example.org/guide"));
        QVERIFY(!frame.tabBar()->isHidden());
        QCOMPARE(frame.titleLabel()->text(), QStringLiteral("Events"));
        QCOMPARE(frame.subtitleLabel()->text(), QStringLiteral("Pick an event."));

        QSignalSpy changed(&frame, &Frame::currentChanged);
        frame.setCurrentIndex(1);
        QCOMPARE(changed.count(), 1);
        QCOMPARE(frame.titleLabel()->text(), QStringLiteral("Live"));
        QVERIFY(frame.subtitleLabel()->isHidden());

        QPixmap pm(28, 28);
        pm.fill(Qt::red);
        frame.setIcon(QIcon(pm));
        applyTheme(QStringLiteral("dark")); // refreshing links must keep the icon
        QVERIFY(!frame.findChildren<QLabel *>().isEmpty());
        bool hasIcon = false;
        for (QLabel *l : frame.findChildren<QLabel *>())
        {
            hasIcon = hasIcon || !l->pixmap().isNull();
        }
        QVERIFY(hasIcon);

        frame.setPageHeader(1, QStringLiteral("Live (2)"), QStringLiteral("Watching."));
        QCOMPARE(frame.titleLabel()->text(), QStringLiteral("Live (2)"));
        QCOMPARE(frame.subtitleLabel()->text(), QStringLiteral("Watching."));

        frame.setStatus(QStringList { QStringLiteral("Server on"), QStringLiteral("192.168.1.10") });
        QCOMPARE(frame.status(), QStringLiteral("Server on · 192.168.1.10"));
    }

    void frame_settings_signal()
    {
        Frame frame;
        QSignalSpy spy(&frame, &Frame::settingsRequested);
        frame.settingsAction()->trigger();
        auto *button = frame.findChild<QPushButton *>();
        QVERIFY(button);
        QCOMPARE(button->text(), QStringLiteral("Settings…"));
        button->click();
        QCOMPARE(spy.count(), 2);
        QCOMPARE(frame.settingsAction()->menuRole(), QAction::PreferencesRole);
        QVERIFY(!frame.settingsAction()->shortcut().isEmpty());
    }

    void details_open_on_problem()
    {
        Details details;
        QVERIFY(!details.isOpen());
        details.setStatus(QStringLiteral("All good"));
        QVERIFY(!details.isOpen());
        details.setStatus(QStringLiteral("Port 53 is taken"), State::Fail);
        QVERIFY(details.isOpen());
        QVERIFY(details.statusLabel()->styleSheet().contains(failColor().name()));
        details.setStatus(QStringLiteral("All good again"));
        QVERIFY(!details.isOpen());

        // Opened by the player: stays open.
        auto *toggle = details.findChild<QToolButton *>();
        QVERIFY(toggle);
        toggle->click();
        QVERIFY(details.isOpen());
        details.setStatus(QStringLiteral("Still good"));
        QVERIFY(details.isOpen());
    }

    void settings_dialog_order()
    {
        SettingsDialog dialog(QStringLiteral("dark"), QStringLiteral("/tmp/pokeplusui-test"));
        dialog.addRow(QStringLiteral("Port"), new QLabel(QStringLiteral("53")));
        dialog.addRow(QStringLiteral("Language"), new QLabel(QStringLiteral("English")));
        QFormLayout *form = dialog.form();
        QCOMPARE(form->rowCount(), 4);
        auto labelAt = [form](int row) { return qobject_cast<QLabel *>(form->itemAt(row, QFormLayout::LabelRole)->widget())->text(); };
        QCOMPARE(labelAt(0), QStringLiteral("Theme"));
        QCOMPARE(labelAt(1), QStringLiteral("Port"));
        QCOMPARE(labelAt(2), QStringLiteral("Language"));
        auto *open = qobject_cast<QPushButton *>(form->itemAt(3, QFormLayout::FieldRole)->widget());
        QVERIFY(open);
        QCOMPARE(open->text(), QStringLiteral("Open data folder"));
        QCOMPARE(dialog.theme(), QStringLiteral("dark"));

        SettingsDialog noFolder(QStringLiteral("nonsense"), QString());
        QCOMPARE(noFolder.form()->rowCount(), 1);
        QCOMPARE(noFolder.theme(), QStringLiteral("auto"));
    }

    void style_installed()
    {
        QVERIFY(qobject_cast<Style *>(QApplication::style()));
        QCOMPARE(static_cast<QProxyStyle *>(QApplication::style())->baseStyle()->name(), QStringLiteral("fusion"));
    }

    void links_use_accent()
    {
        QCOMPARE(QApplication::palette().color(QPalette::Link), Palette::light().accent);
        QLabel *guide = guideLink(QStringLiteral("https://example.org"));
        QVERIFY(guide->text().contains(QStringLiteral("Guide ↗")));
        delete guide;
    }
};

QTEST_MAIN(PokePlusUiTest)
#include "PokePlusUiTest.moc"
