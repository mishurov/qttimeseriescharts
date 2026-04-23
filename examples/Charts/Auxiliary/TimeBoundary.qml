// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import Qt.labs.animation

BoundaryRule {
    property var timeAxis: null
    property int paddingBars: 2
    property int overshootBars: 2
    minimum: timeAxis.barSpacing * (paddingBars + 1) - timeAxis.contentWidth
    maximum: timeAxis.width - timeAxis.barSpacing * (paddingBars + 1)
    minimumOvershoot: timeAxis.barSpacing * overshootBars
    maximumOvershoot: timeAxis.barSpacing * overshootBars
}
