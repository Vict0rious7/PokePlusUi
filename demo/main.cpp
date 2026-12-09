/*
 * This file is part of PokePlusUi.
 * Every component in one framed window, to check the look in light and dark.
 *   PokePlusUiDemo                 the window (Settings… switches the theme)
 *   PokePlusUiDemo --grab <folder> PNGs of each tab and the Settings dialog in light and dark, then quits
 *                                  (works with QT_QPA_PLATFORM=offscreen)
 */

#include <PokePlusUi/PokePlusUi.hpp>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFontDatabase>
#include <QFormLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMainWindow>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QStandardPaths>
#include <QTableWidget>
#include <QVBoxLayout>

using namespace PokePlus;

namespace
{
    // A stand-in icon in the family style: brand orange, a white "+", a navy corner.
    QIcon demoIcon()
    {
        QPixmap pm(256, 256);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath round;
        round.addRoundedRect(QRectF(8, 8, 240, 240), 56, 56);
        p.fillPath(round, QColor(0xF15A24));
        p.setBrush(QColor(0x1B1464));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QRectF(160, 160, 64, 64));
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(108, 56, 40, 144), 12, 12);
        p.drawRoundedRect(QRectF(56, 108, 144, 40), 12, 12);
        return QIcon(pm);
    }

    QWidget *componentsPage()
    {
        auto *page = new QWidget;
        auto *v = new QVBoxLayout(page);
        v->setContentsMargins(16, 14, 16, 14);
        v->setSpacing(12);

        // State card: a pill and one line.
        auto *card = new Card;
        auto *cardRow = new QHBoxLayout;
        cardRow->addWidget(new Pill(State::Ok, QStringLiteral("Works")));
        cardRow->addWidget(new QLabel(QStringLiteral("Server running on 192.168.1.10, port 53.")), 1);
        card->body()->addLayout(cardRow);
        card->body()->addWidget(note(QStringLiteral("A card holds a state or grouped facts, not every block.")));
        v->addWidget(card);

        // Picking: dropdowns filtered to what fits, then one primary action.
        auto *form = new QFormLayout;
        form->setHorizontalSpacing(16);
        auto *game = new QComboBox;
        game->addItems({ QStringLiteral("Platinum"), QStringLiteral("HeartGold"), QStringLiteral("Black 2") });
        auto *language = new QComboBox;
        language->addItems({ QStringLiteral("French"), QStringLiteral("English"), QStringLiteral("German") });
        auto *search = new QLineEdit;
        search->setPlaceholderText(QStringLiteral("Filter events"));
        form->addRow(QStringLiteral("Game"), game);
        form->addRow(QStringLiteral("Language"), language);
        form->addRow(QStringLiteral("Search"), search);
        auto *advances = new QSpinBox;
        advances->setRange(0, 100000);
        advances->setValue(1250);
        auto *radios = new QHBoxLayout;
        auto *exact = new QRadioButton(QStringLiteral("Exact"));
        exact->setChecked(true);
        radios->addWidget(advances, 1);
        radios->addWidget(exact);
        radios->addWidget(new QRadioButton(QStringLiteral("Range")));
        form->addRow(QStringLiteral("Advances"), radios);
        v->addLayout(form);

        auto *buttons = new QHBoxLayout;
        auto *primary = new PrimaryButton(QStringLiteral("Activate event"));
        QObject::connect(primary, &QPushButton::clicked, primary, [primary] {
            const bool active = primary->text().startsWith(QStringLiteral("✓"));
            primary->setText(active ? QStringLiteral("Activate event") : QStringLiteral("✓ Active — click to stop"));
        });
        buttons->addWidget(primary);
        buttons->addWidget(new QPushButton(QStringLiteral("Import files…")));
        auto *disabled = new PrimaryButton(QStringLiteral("Disabled"));
        disabled->setEnabled(false);
        buttons->addWidget(disabled);
        buttons->addStretch();
        buttons->addWidget(guideLink(QStringLiteral("https://vict0rious7.github.io/pokeguideplus/")));
        v->addLayout(buttons);

        // Details: one line, opens by itself on a problem.
        auto *details = new Details;
        details->body()->addWidget(paragraph(QStringLiteral("1. Port 53 is used by another program.<br>2. Quit it, then "
                                                            "press <b>Start</b> again.")));
        details->body()->addWidget(
            copyRow(new QLabel(QStringLiteral("PGP 0.1.0 · DNS bind failed · macOS 15")), QStringLiteral("PGP 0.1.0 DNS bind failed")));
        auto *problem = new QCheckBox(QStringLiteral("Simulate a problem"));
        QObject::connect(problem, &QCheckBox::toggled, details, [details](bool on) {
            if (on)
            {
                details->setStatus(QStringLiteral("✗ DNS could not start: port 53 is taken."), State::Fail);
            }
            else
            {
                details->setStatus(QStringLiteral("✓ DNS, HTTP and HTTPS are running."));
            }
        });
        details->setStatus(QStringLiteral("✓ DNS, HTTP and HTTPS are running."));
        v->addWidget(details);
        v->addWidget(problem);

        auto *pills = new QHBoxLayout;
        pills->addWidget(new Pill(State::Ok, QStringLiteral("✓ Works")));
        pills->addWidget(new Pill(State::Warn, QStringLiteral("Check this")));
        pills->addWidget(new Pill(State::Fail, QStringLiteral("✗ Broken")));
        pills->addStretch();
        v->addLayout(pills);

        auto *drop = new DropZone(QStringLiteral("Drop event files or folders here"));
        v->addWidget(drop);
        v->addStretch();
        return page;
    }

    QWidget *tablePage()
    {
        auto *page = new QWidget;
        auto *v = new QVBoxLayout(page);
        v->setContentsMargins(16, 14, 16, 14);
        v->setSpacing(10);

        auto *timer = new QLabel(QStringLiteral("00:14.832"));
        QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        mono.setPointSizeF(mono.pointSizeF() * 2.6);
        timer->setFont(mono);
        v->addWidget(timer);
        v->addWidget(note(QStringLiteral("Numbers that tick use the system monospace font, large.")));

        auto *table = new QTableWidget(6, 4);
        table->setHorizontalHeaderLabels(
            { QStringLiteral("Seed"), QStringLiteral("Advance"), QStringLiteral("Shiny"), QStringLiteral("IVs") });
        const QStringList seeds { "0x1E4A", "0x9C02", "0x77F1", "0x0B3D", "0xD45A", "0x3E9C" };
        for (int r = 0; r < 6; ++r)
        {
            table->setItem(r, 0, new QTableWidgetItem(seeds[r]));
            table->setItem(r, 1, new QTableWidgetItem(QString::number(120 + r * 37)));
            table->setItem(r, 2, new QTableWidgetItem(r == 2 ? QStringLiteral("Star") : QStringLiteral("-")));
            table->setItem(r, 3, new QTableWidgetItem(QStringLiteral("31/31/31/%1/31/31").arg(30 - r)));
        }
        table->setAlternatingRowColors(true);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->selectRow(2);
        table->horizontalHeader()->setStretchLastSection(true);
        table->verticalHeader()->hide();
        v->addWidget(table, 1);
        return page;
    }

    QWidget *textPage()
    {
        auto *page = new QWidget;
        auto *v = new QVBoxLayout(page);
        v->setContentsMargins(16, 14, 16, 14);
        v->setSpacing(10);
        addHeader(v, QStringLiteral("Dialog title"), QStringLiteral("addHeader(): a title ×1.4 bold and one grey line, for dialogs."));
        v->addWidget(line());
        v->addWidget(paragraph(QStringLiteral("A paragraph with a <a href=\"https://example.org\">link in the accent</a> and "
                                              "<b>bold</b> text. Sentence case in PTP / PGP; Title Case in PFP.")));
        v->addWidget(note(QStringLiteral("A note: one line in muted, ×0.92.")));
        auto *states = new QHBoxLayout;
        for (const auto &[text, colour] : { std::pair { QStringLiteral("✓ ok text"), okColor() },
                                            { QStringLiteral("! warn text"), warnColor() },
                                            { QStringLiteral("✗ fail text"), failColor() } })
        {
            auto *l = new QLabel(text);
            l->setStyleSheet(QStringLiteral("color: %1;").arg(colour.name()));
            states->addWidget(l);
        }
        states->addStretch();
        v->addLayout(states);
        auto *off = new QLineEdit(QStringLiteral("A disabled field"));
        off->setEnabled(false);
        v->addWidget(off);
        auto *check = new QCheckBox(QStringLiteral("A check box"));
        check->setChecked(true);
        v->addWidget(check);
        v->addStretch();
        return page;
    }

    SettingsDialog *makeSettings(QWidget *parent)
    {
        auto *dialog = new SettingsDialog(currentTheme(), QStandardPaths::writableLocation(QStandardPaths::AppDataLocation), parent);
        auto *sounds = new QCheckBox(QStringLiteral("Play a sound when a gift is sent"));
        sounds->setChecked(true);
        dialog->addRow(QStringLiteral("Sound"), sounds);
        auto *port = new QComboBox;
        port->addItems({ QStringLiteral("53 (default)"), QStringLiteral("5353") });
        dialog->addRow(QStringLiteral("DNS port"), port);
        return dialog;
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("PokePlusUiDemo"));
    applyTheme(QStringLiteral("auto"));

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("PokePlusUi Demo 0.1.0"));
    auto *frame = new Frame;
    frame->setIcon(demoIcon());
    frame->addPage(componentsPage(), QStringLiteral("Components"), QStringLiteral("Components"),
                   QStringLiteral("Card, pills, dropdowns, the primary button, Details and a drop zone."),
                   QStringLiteral("https://vict0rious7.github.io/pokeguideplus/"));
    frame->addPage(tablePage(), QStringLiteral("Table"), QStringLiteral("Table"),
                   QStringLiteral("Alternate rows, selection and a ticking number."));
    frame->addPage(textPage(), QStringLiteral("Text"), QStringLiteral("Text"), QStringLiteral("Titles, paragraphs, notes, links, states."));
    auto *pill = new Pill(State::Ok, QStringLiteral("Server on"));
    frame->addStatusWidget(pill);
    auto updateStatus = [frame] {
        frame->setStatus({ QStringLiteral("PokePlusUi 0.1.0"), isDark() ? QStringLiteral("Dark") : QStringLiteral("Light"),
                           QStringLiteral("3 events") });
    };
    updateStatus();
    window.setCentralWidget(frame);
    window.resize(720, 640);

    QObject::connect(frame, &Frame::settingsRequested, &window, [&window, updateStatus] {
        SettingsDialog *dialog = makeSettings(&window);
        if (dialog->exec() == QDialog::Accepted)
        {
            applyTheme(dialog->theme());
            updateStatus();
        }
        dialog->deleteLater();
    });

    const QStringList args = QApplication::arguments();
    const qsizetype grab = args.indexOf(QStringLiteral("--grab"));
    if (grab >= 0 && grab + 1 < args.size())
    {
        const QDir folder(args.at(grab + 1));
        QDir().mkpath(folder.path());
        window.show();
        for (const QString &theme : { QStringLiteral("light"), QStringLiteral("dark") })
        {
            applyTheme(theme);
            updateStatus();
            for (int i = 0; i < frame->count(); ++i)
            {
                frame->setCurrentIndex(i);
                QApplication::processEvents();
                window.grab().save(
                    folder.filePath(QStringLiteral("%1-%2-%3.png").arg(i + 1).arg(frame->tabBar()->tabText(i).toLower(), theme)));
            }
            // The problem state: Details opened by itself.
            frame->setCurrentIndex(0);
            frame->page(0)->findChild<QCheckBox *>()->setChecked(true);
            QApplication::processEvents();
            window.grab().save(folder.filePath(QStringLiteral("4-problem-%1.png").arg(theme)));
            frame->page(0)->findChild<QCheckBox *>()->setChecked(false);

            SettingsDialog *dialog = makeSettings(&window);
            dialog->show();
            QApplication::processEvents();
            dialog->grab().save(folder.filePath(QStringLiteral("5-settings-%1.png").arg(theme)));
            delete dialog;
        }
        return 0;
    }

    window.show();
    return app.exec();
}
