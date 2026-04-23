// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick.Layouts
import '../Charts'

ColumnLayout {
    width: parent.width
    property real padding: 20

    Heading {
        text: qsTr("Shared axes, custom axis labels formatter. Four.qml")
    }
    ChartContainer {
        height: four.height
        Four { id: four }
    }

    Heading {
        text: qsTr("Scale modes, multiple axes event handling. Scales.qml")
    }
    ChartContainer {
        height: scales.height
        Scales { id: scales }
        Layout.bottomMargin: parent.padding * 0.7
    }
}
