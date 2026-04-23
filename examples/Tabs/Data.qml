// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick.Layouts
import '../Charts'

ColumnLayout {
    width: parent.width
    property real padding: 20

    Heading {
        text: qsTr("Data manipulation via model. Model.qml")
    }
    ChartContainer {
        height: model.height
        Model { id: model }
    }

    Heading {
        text: qsTr("Date range selection, updating model from C++/Python. Range.qml, External.qml")
    }

    ChartContainer {
        height: Math.max(range.height, external.height)
        RowLayout {
            anchors.fill: parent
            Range {
                id: range
                Layout.fillWidth: true
            }
            External {
                id: external
                Layout.fillWidth: true
            }
        }
        Layout.bottomMargin: parent.padding * 0.7
    }
}
