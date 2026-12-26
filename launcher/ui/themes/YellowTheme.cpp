// SPDX-License-Identifier: GPL-3.0-only
/*
 *  HolyPrism - Minecraft Launcher (cracked edition)
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "YellowTheme.h"

#include <QObject>

QString YellowTheme::id()
{
    return "yellow";
}

QString YellowTheme::name()
{
    return QObject::tr("Holy Yellow");
}

QPalette YellowTheme::colorScheme()
{
    QPalette yellowPalette;
    yellowPalette.setColor(QPalette::Window, QColor(255, 252, 230));
    yellowPalette.setColor(QPalette::WindowText, QColor(60, 50, 0));
    yellowPalette.setColor(QPalette::Base, QColor(255, 255, 240));
    yellowPalette.setColor(QPalette::AlternateBase, QColor(250, 246, 214));
    yellowPalette.setColor(QPalette::ToolTipBase, QColor(80, 70, 20));
    yellowPalette.setColor(QPalette::ToolTipText, QColor(255, 255, 220));
    yellowPalette.setColor(QPalette::Text, QColor(40, 35, 0));
    yellowPalette.setColor(QPalette::Button, QColor(255, 235, 150));
    yellowPalette.setColor(QPalette::ButtonText, QColor(60, 50, 0));
    yellowPalette.setColor(QPalette::BrightText, QColor(255, 87, 36));
    yellowPalette.setColor(QPalette::Link, QColor(184, 134, 11));
    yellowPalette.setColor(QPalette::Highlight, QColor(255, 193, 7));
    yellowPalette.setColor(QPalette::HighlightedText, QColor(60, 50, 0));
    return fadeInactive(yellowPalette, fadeAmount(), fadeColor());
}

double YellowTheme::fadeAmount()
{
    return 0.5;
}

QColor YellowTheme::fadeColor()
{
    return QColor(255, 252, 230);
}

bool YellowTheme::hasStyleSheet()
{
    return false;
}

QString YellowTheme::appStyleSheet()
{
    return QString();
}

QString YellowTheme::tooltip()
{
    return QObject::tr("A bright yellow theme fit for a holy launcher.");
}
