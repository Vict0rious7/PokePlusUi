/*
 * This file is part of PokePlusUi.
 */

#include "SettingsDialog.hpp"
#include <QComboBox>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QDir>
#include <QFormLayout>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

namespace PokePlus
{
    SettingsDialog::SettingsDialog(const QString &theme, const QString &dataFolder, QWidget *parent) :
        QDialog(parent), form_(new QFormLayout), theme_(new QComboBox)
    {
        setWindowTitle(QCoreApplication::translate("PokePlus", "Settings"));
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(20, 18, 20, 16);
        v->setSpacing(16);
        form_->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        form_->setRowWrapPolicy(QFormLayout::DontWrapRows);
        form_->setLabelAlignment(Qt::AlignLeft);
        form_->setHorizontalSpacing(16);
        form_->setVerticalSpacing(10);

        theme_->addItem(QCoreApplication::translate("PokePlus", "Automatic"), QStringLiteral("auto"));
        theme_->addItem(QCoreApplication::translate("PokePlus", "Dark"), QStringLiteral("dark"));
        theme_->addItem(QCoreApplication::translate("PokePlus", "Light"), QStringLiteral("light"));
        theme_->setCurrentIndex(std::max(0, theme_->findData(theme)));
        form_->addRow(QCoreApplication::translate("PokePlus", "Theme"), theme_);

        if (!dataFolder.isEmpty())
        {
            // Opens the file browser, not a dialog: no "…".
            auto *open = new QPushButton(QCoreApplication::translate("PokePlus", "Open data folder"));
            open->setToolTip(QDir::toNativeSeparators(dataFolder));
            connect(open, &QPushButton::clicked, this, [dataFolder] {
                QDir().mkpath(dataFolder);
                QDesktopServices::openUrl(QUrl::fromLocalFile(dataFolder));
            });
            form_->addRow(QCoreApplication::translate("PokePlus", "Data"), open);
        }
        v->addLayout(form_);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        v->addWidget(buttons);
        setMinimumWidth(420);
    }

    void SettingsDialog::addRow(const QString &label, QWidget *field)
    {
        form_->insertRow(nextRow_++, label, field);
    }

    void SettingsDialog::addRow(QWidget *widget)
    {
        form_->insertRow(nextRow_++, widget);
    }

    QString SettingsDialog::theme() const
    {
        return theme_->currentData().toString();
    }

    QFormLayout *SettingsDialog::form() const
    {
        return form_;
    }
}
