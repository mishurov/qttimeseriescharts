// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls

Rectangle {
    implicitHeight: 6
    color: '#888'
    opacity: SplitHandle.hovered ? 0.4 : 0.2
    SplitHandle.onHoveredChanged: {
        if (typeof verticalCrosshair != 'undefined')
            verticalCrosshair.opacity = 1;
    }
}
