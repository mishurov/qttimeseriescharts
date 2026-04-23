// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick

WheelHandler {
    property var timeAxis: null
    property var timeAxes: []
    property var valueAxis: null
    property var valueAxes: []
    property var dragHandler: null
    property var behaviorAnimations: []
    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
    orientation: Qt.Vertical | Qt.Horizontal

    property var prevTimeStamp: 0;
    property real dx: 0;
    property real dy: 0;

    onWheel: event => {
        if (behaviorAnimations.some(ba => ba.running))
            return;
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
        const axis = ctl ? valueAxis : timeAxis;
        const axes = ctl ? valueAxes : timeAxes;
        const center = ctl ? event.y : event.x;
        for (const a of axes.concat([axis]).filter(a => a))
            shift ? a.zoom(scale, center) : a.zoom(scale);
        event.accepted = true
    }
}

