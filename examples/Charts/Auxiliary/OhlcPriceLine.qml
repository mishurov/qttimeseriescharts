// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtTimeSeriesCharts

AxisLine {
    property var ohlcSeries: null
    property var dataGenerator: null

    orientation: Qt.Horizontal
    dashPattern: [2, 2]

    function handleChange() {
        const mapper = ohlcSeries.modelMapper;
        const len = mapper.size();
        if (len < 1) {
            opacity = 0;
            return;
        }

        let index = ohlcSeries.lastVisibleIndex();
        if (index < 0) {
            return;
        }

        const animation = ohlcSeries.lastValueAnimation;
        let close = animation.enabled && animation.isRunning()
            ? animation.currentValue()
            : mapper.close(index);
        const logicalClose = ohlcSeries.valueToLogical(close);
        const open = mapper.open(index);
        let newY = valueAxis.logicalToCoordinate(logicalClose);
        newY = valueAxis.mapToItem(parent, 0, newY).y;

        const ap = ohlcSeries.candlestickAppearance;
        color = close > open ? ap.bodyUpColor : ap.bodyDownColor;
        if (valueAxis.scaleMode == ValueAxis.Percentage
            || valueAxis.scaleMode == ValueAxis.IndexedTo100)
            close = logicalClose;
        text = close.toFixed(2);
        y = newY - height * 0.5;
        opacity = 1
    }

    Component.onCompleted: () => {
        valueAxis.visibleLogicalRangeChanged.connect(handleChange);
        ohlcSeries.lastValueAnimation.valueChanged.connect(handleChange);
    }
}
