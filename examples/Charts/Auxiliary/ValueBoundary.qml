// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import Qt.labs.animation

BoundaryRule {
    property var valueAxis: null
    property real paddingPercents: 20
    property real overshootPercents: 20
    minimum: paddingPercents * 0.01 * valueAxis.height - valueAxis.contentHeight
    maximum: valueAxis.height - paddingPercents * 0.01 * valueAxis.height
    minimumOvershoot: overshootPercents * 0.01 * valueAxis.height
    maximumOvershoot: overshootPercents * 0.01 * valueAxis.height
}
