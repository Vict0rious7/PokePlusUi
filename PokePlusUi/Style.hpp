/*
 * This file is part of PokePlusUi, the shared look of the Poke*Plus apps.
 * Fusion, with field and check box outlines that stay visible in dark: Fusion draws them from Window.darker(140),
 * which disappears on the Ember dark ground. applyTheme() installs it.
 */

#ifndef POKEPLUSUI_STYLE_HPP
#define POKEPLUSUI_STYLE_HPP

#include <QProxyStyle>

namespace PokePlus
{
    class Style : public QProxyStyle
    {
        Q_OBJECT
    public:
        Style();

        void drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter,
                           const QWidget *widget = nullptr) const override;
        void drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter,
                                const QWidget *widget = nullptr) const override;
    };
}

#endif
