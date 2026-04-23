// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtTimeSeriesCharts

ConstantLine {
    property var timeAxis: null
    property var valueAxis: null
    property var secondaryValueAxis: null
    property string text: ''
    property string secondaryText: ''
    property color textColor: 'black'
    property real cornerRadius: 0
    property var locale: Qt.locale()
    orientation: Qt.Horizontal
    color: '#888'
    dashPattern: [4, 4]
    x: {
        if (orientation != Qt.Horizontal)
            return 0;
        let retX = 0;
        retX += valueAxis?.ticksAlignment == Qt.AlignRight ? valueAxis.width : 0;
        retX += secondaryValueAxis?.ticksAlignment == Qt.AlignRight
            ? secondaryValueAxis.width
            : 0;
        return retX;
    }
    width: (
        orientation == Qt.Horizontal
        ? parent.width - (valueAxis?.width ?? 0) - (secondaryValueAxis?.width ?? 0)
        : 1
    )
    y: (
        orientation == Qt.Vertical
        ? timeAxis?.ticksAlignment == Qt.AlignBottom
            ? timeAxis.height
            : 0
        : 0
    )
    height: (
        orientation == Qt.Vertical
        ? parent.height - (timeAxis?.height ?? 0)
        : 1
    )
    opacity: 0
    Behavior on opacity {
        NumberAnimation { duration: 300 }
    }
    AxisLineLabel {
        timeAxis: parent.timeAxis
        valueAxis: parent.valueAxis
        text: parent.text
    }
    AxisLineLabel {
        timeAxis: parent.timeAxis
        valueAxis: parent.secondaryValueAxis
        text: parent.secondaryText
        opacity: parent.secondaryText != '' ? 1 : 0
        Behavior on opacity {
            NumberAnimation { duration: 300 }
        }
    }
}
