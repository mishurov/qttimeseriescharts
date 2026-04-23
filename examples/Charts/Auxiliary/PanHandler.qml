// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick

DragHandler {
    parent: null
    property var timeAxis: null
    property var timeAxes: []
    property var valueAxis: null
    property var valueAxes: []
    target: null
    onTranslationChanged: delta => {
        for (const a of timeAxes.concat([timeAxis]).filter(a => a))
            //a.pan(delta.x);
            a.contentX += delta.x;
        for (const a of valueAxes.concat([valueAxis]).filter(a => a))
            //a.pan(delta.y);
            a.contentY += delta.y;
        // TODO Boundaries don't work if pan set via method
    }
}
