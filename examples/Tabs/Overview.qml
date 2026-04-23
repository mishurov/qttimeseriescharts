// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick.Layouts
import '../Charts'

ColumnLayout {
    width: parent.width
    property real padding: 20
    Heading {
        text: qsTr("Trading chart with flickable interaction and resizable panes. Intro.qml")
    }
    ChartContainer {
        height: intro.height
        Intro { id: intro }
    }

    Heading {
        text: qsTr("Color data, dash patterns, n-gons, rounded corners, area with baseline, custom grid and axis position. Colorful.qml")
    }
    ChartContainer {
        height: colorful.height
        Colorful { id: colorful }
        Layout.bottomMargin: parent.padding * 0.7
    }
}
