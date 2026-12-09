/*
 * This file is part of PokePlusUi.
 */

#include "Style.hpp"
#include "Palette.hpp"
#include <QPainter>
#include <QStyleFactory>
#include <QStyleOption>

namespace PokePlus
{
    namespace
    {
        // Between border and muted: visible on ground and surface without looking like text.
        QColor outline()
        {
            const Palette &p = Palette::current();
            return QColor::fromRgbF((p.muted.redF() + p.border.redF() * 2) / 3, (p.muted.greenF() + p.border.greenF() * 2) / 3,
                                    (p.muted.blueF() + p.border.blueF() * 2) / 3);
        }

        bool needsOutline(const QStyleOption *option)
        {
            return Palette::current().isDark && !(option->state & QStyle::State_HasFocus);
        }

        void strokeRounded(QPainter *painter, const QRect &rect, qreal radius)
        {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            painter->setPen(QPen(outline(), 1));
            painter->setBrush(Qt::NoBrush);
            painter->drawRoundedRect(QRectF(rect).adjusted(0.5, 0.5, -0.5, -0.5), radius, radius);
            painter->restore();
        }
    }

    Style::Style() : QProxyStyle(QStyleFactory::create(QStringLiteral("Fusion")))
    {
        setObjectName(QStringLiteral("pokeplus-fusion"));
    }

    void Style::drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const
    {
        QProxyStyle::drawPrimitive(element, option, painter, widget);
        if (!needsOutline(option))
        {
            return;
        }
        switch (element)
        {
        case PE_FrameLineEdit:
            strokeRounded(painter, option->rect, 2);
            break;
        case PE_IndicatorCheckBox:
            strokeRounded(painter, option->rect.adjusted(1, 1, -1, -1), 1);
            break;
        case PE_IndicatorRadioButton:
        {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            painter->setPen(QPen(outline(), 1));
            painter->setBrush(Qt::NoBrush);
            painter->drawEllipse(QRectF(option->rect).adjusted(1.5, 1.5, -1.5, -1.5));
            painter->restore();
            break;
        }
        default:
            break;
        }
    }

    void Style::drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter,
                                   const QWidget *widget) const
    {
        QProxyStyle::drawComplexControl(control, option, painter, widget);
        if (control == CC_SpinBox && needsOutline(option))
        {
            if (const auto *spin = qstyleoption_cast<const QStyleOptionSpinBox *>(option); spin && spin->frame)
            {
                strokeRounded(painter, option->rect, 2);
            }
        }
    }
}
