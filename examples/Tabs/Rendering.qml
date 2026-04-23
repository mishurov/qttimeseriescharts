// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick.Layouts
import '../Charts'

ColumnLayout {
    width: parent.width
    property real padding: 20
    Heading {
        text: qsTr("Candles, band, histogram, custom grid lines for axes. Candles.qml")
    }
    ChartContainer {
        height: candles.height
        Candles { id: candles }
    }

    Heading {
        text: qsTr("Lines, area, stepped, dash patterns, base value, ngons on hover. Area.qml")
    }
    ChartContainer {
        height: area.height
        Area { id: area }
    }

    Heading {
        text: qsTr("Histogram, custom stroke, color data, smoothed colors. Histogram.qml")
    }
    ChartContainer {
        height: histogram.height
        Histogram { id: histogram }
    }

    Heading {
        text: qsTr("Light and dark themes, custom colors, font, axis lines, candles. Themes.qml")
    }
    ChartContainer {
        height: themes.height
        Themes { id: themes }
        Layout.bottomMargin: parent.padding * 0.7
    }
}
