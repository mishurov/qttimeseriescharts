// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick

Flickable {
    anchors.fill: parent
    flickableDirection: Flickable.HorizontalFlick

    property var timeAxis: null
    property var valueAxis: null

    property real prevContentX: 0
    property real prevContentY: 0
    property bool panXEnabled: true
    property bool panYEnabled: true
    property real leftPadding: 2
    property real rightPadding: 2

    WheelHandler {
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
        orientation: Qt.Vertical | Qt.Horizontal
        property var prevTimeStamp: 0;
        property real dx: 0;
        property real dy: 0;


        onWheel: event => {
            const timeStamp = Date.now();
            dx += event.angleDelta.x;
            dy += event.angleDelta.y;
            // fix for MacOS too frequent emit
            if (timeStamp - prevTimeStamp < 16)
                return;
            prevTimeStamp = timeStamp;
            const horizontal = Math.abs(dx) > Math.abs(dy);
            const angle = horizontal ? dx : dy;
            dx = 0;
            dy = 0;
            const scale = Math.pow(1.001, angle);
            const ctl = event.modifiers & Qt.ControlModifier;
            const shift = event.modifiers & Qt.ShiftModifier || horizontal;
            const center = ctl ? event.y - contentY : event.x - contentX;
            const axis = ctl ? valueAxis : timeAxis;
            shift ? axis.zoom(scale, center) : axis.zoom(scale);
            event.accepted = true
        }
        onActiveChanged: {
            if (!active)
                returnToBounds();
            else
                prevTimeStamp = Date.now();
        }
    }

    function adjustTimeAxisContent() {
        const bar = timeAxis.barSpacing;
        panXEnabled = false;
        contentWidth = timeAxis.contentWidth + (leftPadding + rightPadding - 0.5) * bar;
        let newContentX = -timeAxis.contentX + (leftPadding - 0.5) * bar;
        if (contentWidth < timeAxis.width)
            newContentX += timeAxis.width - contentWidth;
        contentX = newContentX;
        prevContentX = newContentX;
        panXEnabled = true;
    }

    function adjustValueAxisContent() {
        panYEnabled = false;
        contentHeight = valueAxis.contentHeight;
        let newContentY = -valueAxis.contentY;
        if (contentHeight < valueAxis.height)
            newContentY += (valueAxis.height - contentHeight) * 0.5;
        contentY = newContentY;
        prevContentY = newContentY;
        panYEnabled = true;
    }

    Component.onCompleted: () => {
        timeAxis.widthChanged.connect(() => Qt.callLater(adjustTimeAxisContent));
        timeAxis.contentWidthChanged.connect(adjustTimeAxisContent);
        valueAxis.heightChanged.connect(() => Qt.callLater(adjustValueAxisContent));
        valueAxis.contentHeightChanged.connect(adjustValueAxisContent);
    }

    onContentXChanged: {
        if (!panXEnabled)
            return;
        timeAxis.pan(prevContentX - contentX);
        prevContentX = contentX;
    }

    onContentYChanged: {
        if (!panYEnabled)
            return;
        valueAxis.pan(prevContentY - contentY);
        prevContentY = contentY;
    }
}
