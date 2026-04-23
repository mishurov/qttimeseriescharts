// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick.Layouts
import '../Charts'

ColumnLayout {
    width: parent.width
    property real padding: 20

    Heading {
        text: qsTr("Spring animation on pan, return to bounds, flickable pane. Panning.qml")
    }
    ChartContainer {
        height: panning.height
        Panning { id: panning }
    }

    Heading {
        text: qsTr("Data change animation, autoscale animation. Animating.qml")
    }
    ChartContainer {
        height: animating.height
        Animating { id: animating }
        Layout.bottomMargin: parent.padding * 0.7
    }
}
