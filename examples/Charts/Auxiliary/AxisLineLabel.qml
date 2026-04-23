// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick

Rectangle {
    id: rectangle
    property var timeAxis: null
    property var valueAxis: null
    property string text: "12.00"
    //visible: timeAxis && valueAxis
    anchors.left: (
        parent.orientation == Qt.Horizontal
        && valueAxis && valueAxis.ticksAlignment == Qt.AlignLeft
        ? parent.right : undefined
    )
    anchors.right: (
        parent.orientation == Qt.Horizontal
        && valueAxis && valueAxis.ticksAlignment == Qt.AlignRight
        ? parent.left : undefined
    )
    anchors.top: (
        parent.orientation == Qt.Vertical
        && timeAxis && timeAxis.ticksAlignment == Qt.AlignTop
        ? parent.bottom : undefined
    )
    anchors.bottom: (
        parent.orientation == Qt.Vertical
        && timeAxis && timeAxis.ticksAlignment == Qt.AlignBottom
        ? parent.top : undefined
    )
    anchors.horizontalCenter: (parent.orientation == Qt.Vertical
        ? parent.horizontalCenter
        : undefined)
    anchors.verticalCenter: (parent.orientation == Qt.Horizontal
        ? parent.verticalCenter
        : undefined)
    width: (parent.orientation == Qt.Vertical
        ? text.width + 14
        : valueAxis ? valueAxis.width : 0)
    Behavior on width {
        NumberAnimation { duration: 100 }
    }
    height: (parent.orientation == Qt.Horizontal
        ? text.height + 6
        : timeAxis ? timeAxis.height : 0)
    color: parent.color
    radius: parent.cornerRadius
    Text {
        id: text
        y: (
            parent.parent.orientation == Qt.Vertical
            ? timeAxis
                ? timeAxis.ticksAlignment == Qt.AlignBottom
                    ? parent.height - height - timeAxis.ticksLength - timeAxis.borderWidth + 2
                    : timeAxis.ticksLength + timeAxis.borderWidth - 2
                : 0
            : 0
        )
        x: (
            rectangle.parent.orientation == Qt.Horizontal
            ? valueAxis
                ? valueAxis.ticksAlignment == Qt.AlignRight
                    ? parent.width - width - valueAxis.ticksLength - valueAxis.borderWidth - 1
                    : valueAxis.ticksLength + valueAxis.borderWidth + 1
                : 0
            : 0
        )
        anchors.horizontalCenter: (rectangle.parent.orientation == Qt.Vertical
            ? parent.horizontalCenter
            : undefined)
        anchors.verticalCenter: (rectangle.parent.orientation == Qt.Horizontal
            ? parent.verticalCenter
            : undefined)
        text: parent.text
        color: parent.parent.textColor
        font.pixelSize: (rectangle.parent.orientation == Qt.Horizontal
            ? valueAxis
                ? valueAxis.font.pixelSize
                : Qt.application.font.pixelSize
            : timeAxis
                ? timeAxis.font.pixelSize
                : Qt.application.font.pixelSize
        )
        font.bold: (rectangle.parent.orientation == Qt.Horizontal
            ? valueAxis
                ? valueAxis.font.bold
                : Qt.application.font.bold
            : timeAxis
                ? timeAxis.font.bold
                : Qt.application.font.bold
        )
    }
}

