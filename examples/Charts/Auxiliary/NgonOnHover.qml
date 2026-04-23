// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtTimeSeriesCharts

NGons {
    property point pointerPosition: Qt.point(0, 0)
    property int timeIndex: -1
    property bool hovered: false
    property var timeAxis: null
    property var valueAxis: null
    property var series: null
    property real radiusMultiplier: 1
    property real minRadius: 4
    property real value: 0
    property var dataColor: null;
    sideCount: 4
    fillColors: ['white']
    strokeColor: 'black'
    strokeWidth: 1
    cornerRadius: radiuses[0]
    opacity: 0

    coordinates: [Qt.point(0, 0)]
    onHoveredChanged: {
        opacity = +hovered;
    }
    onPointerPositionChanged: {
        if (timeIndex < 0) {
            opacity = 0;
            return;
        }
        const ngonX = pointerPosition.x;
        const seriesIndex = series.timeIndexToIndex(timeIndex);
        const mapper = series.modelMapper;
        const seriesSize = mapper.size();
        if (seriesIndex < 0 || seriesIndex >= seriesSize) {
            opacity = 0;
            return;
        }
        value = mapper.value(seriesIndex);
        const logical = series.valueToLogical(value);
        if (!isFinite(logical))
            return;
        const ngonY = valueAxis.logicalToCoordinate(logical);
        dataColor = mapper.color ? mapper.color(seriesIndex) : null;
        coordinates = [Qt.point(ngonX, ngonY)];
        const spacingRadius = timeAxis.barSpacing * 0.2;
        radiuses = [Math.max(minRadius, spacingRadius) * radiusMultiplier];
        opacity = 1;
    }
}
