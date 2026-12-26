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
#include "BlueTheme.h"

#include <QObject>

QString BlueTheme::id()
{
    return "blue";
}

QString BlueTheme::name()
{
    return QObject::tr("Ocean Blue");
}

QPalette BlueTheme::colorScheme()
{
    QPalette palette;
    // Deep blue backgrounds with light blue accents
    palette.setColor(QPalette::Window, QColor(16, 32, 56));
    palette.setColor(QPalette::WindowText, QColor(178, 210, 255));
    palette.setColor(QPalette::Base, QColor(24, 44, 72));
    palette.setColor(QPalette::AlternateBase, QColor(32, 56, 88));
    palette.setColor(QPalette::ToolTipBase, QColor(100, 160, 230));
    palette.setColor(QPalette::ToolTipText, QColor(16, 32, 56));
    palette.setColor(QPalette::Text, QColor(200, 225, 255));
    palette.setColor(QPalette::Button, QColor(30, 52, 84));
    palette.setColor(QPalette::ButtonText, QColor(178, 210, 255));
    palette.setColor(QPalette::BrightText, QColor(255, 87, 36));
    palette.setColor(QPalette::Link, QColor(100, 180, 255));
    palette.setColor(QPalette::Highlight, QColor(70, 130, 220));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double BlueTheme::fadeAmount()
{
    return 0.4;
}

QColor BlueTheme::fadeColor()
{
    return QColor(16, 32, 56);
}

bool BlueTheme::hasStyleSheet()
{
    return false;
}

QString BlueTheme::appStyleSheet()
{
    return QString();
}

QString BlueTheme::tooltip()
{
    return QObject::tr("Deep ocean blue theme with light blue accents.");
}
