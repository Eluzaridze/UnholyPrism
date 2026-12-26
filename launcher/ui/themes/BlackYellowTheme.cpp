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
#include "BlackYellowTheme.h"

#include <QObject>

QString BlackYellowTheme::id()
{
    return "blackyellow";
}

QString BlackYellowTheme::name()
{
    return QObject::tr("Black & Gold");
}

QPalette BlackYellowTheme::colorScheme()
{
    QPalette palette;
    // Dark black backgrounds with yellow/gold accents
    palette.setColor(QPalette::Window, QColor(18, 18, 18));
    palette.setColor(QPalette::WindowText, QColor(255, 213, 79));
    palette.setColor(QPalette::Base, QColor(28, 28, 28));
    palette.setColor(QPalette::AlternateBase, QColor(38, 38, 38));
    palette.setColor(QPalette::ToolTipBase, QColor(255, 193, 7));
    palette.setColor(QPalette::ToolTipText, QColor(18, 18, 18));
    palette.setColor(QPalette::Text, QColor(255, 235, 150));
    palette.setColor(QPalette::Button, QColor(35, 35, 35));
    palette.setColor(QPalette::ButtonText, QColor(255, 213, 79));
    palette.setColor(QPalette::BrightText, QColor(255, 87, 36));
    palette.setColor(QPalette::Link, QColor(255, 193, 7));
    palette.setColor(QPalette::Highlight, QColor(255, 193, 7));
    palette.setColor(QPalette::HighlightedText, QColor(18, 18, 18));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double BlackYellowTheme::fadeAmount()
{
    return 0.4;
}

QColor BlackYellowTheme::fadeColor()
{
    return QColor(18, 18, 18);
}

bool BlackYellowTheme::hasStyleSheet()
{
    return false;
}

QString BlackYellowTheme::appStyleSheet()
{
    return QString();
}

QString BlackYellowTheme::tooltip()
{
    return QObject::tr("Dark theme with golden yellow accents.");
}
