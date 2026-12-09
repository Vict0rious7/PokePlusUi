/*
 * This file is part of PokePlusUi, the shared look of the Poke*Plus apps.
 * The Settings dialog skeleton (Docs/Design/DESIGN-SPEC.md §6): Theme first, the app's own rows, Open data folder
 * last, OK / Cancel. The app saves the values on accept and calls applyTheme(theme()).
 */

#ifndef POKEPLUSUI_SETTINGSDIALOG_HPP
#define POKEPLUSUI_SETTINGSDIALOG_HPP

#include <QDialog>

class QComboBox;
class QFormLayout;

namespace PokePlus
{
    class SettingsDialog : public QDialog
    {
        Q_OBJECT
    public:
        // theme: "auto", "dark" or "light". An empty dataFolder leaves out the Open data folder row.
        SettingsDialog(const QString &theme, const QString &dataFolder, QWidget *parent = nullptr);

        // The app's own rows, between Theme and Open data folder.
        void addRow(const QString &label, QWidget *field);
        void addRow(QWidget *widget);
        QString theme() const;
        QFormLayout *form() const;

    private:
        QFormLayout *form_;
        QComboBox *theme_;
        int nextRow_ = 1;
    };
}

#endif
