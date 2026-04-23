// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtTimeSeriesCharts
import './Auxiliary'


Item {
    width: parent.width
    height: 400

    GridLayout {
        anchors.fill: parent
        columns: 2
        columnSpacing: 0
        rowSpacing: 0

        DataGenerator { id: dataGenerator }

        function alignNGons(series, ngons, timeAxis, valueAxis) {
            const mapper = series.modelMapper;
            const seriesSize = mapper.size();
            if (seriesSize <= 0)
                return;
            const minSeriesIndex =series.firstVisibleIndex();
            if (minSeriesIndex < 0)
                return;
            const maxSeriesIndex = series.lastVisibleIndex();
            if (maxSeriesIndex < 0)
                return;
            const coordinates = [];
            for (let i = minSeriesIndex; i <= maxSeriesIndex; i++) {
                const ti = series.indexToTimeIndex(i);
                if (ti < 0)
                    continue;
                const x = timeAxis.logicalToCoordinate(ti);
                const value = mapper.value(i);
                const logical = series.valueToLogical(value);
                if (!isFinite(logical))
                    continue;
                const y = valueAxis.logicalToCoordinate(logical);
                coordinates.push(Qt.point(x, y));
            }
            ngons.coordinates = coordinates;
            ngons.radiuses = [timeAxis.barSpacing * 0.2];
        }

        function alignAllNGons() {
            alignNGons(colorSeriesUp, fiveGons, timeAxis, topAxis);
            alignNGons(colorSeriesDown, threeGons, timeAxis, topAxis);
        }

        Component.onCompleted: {
            const numPoints = 100;
            const seed = 'ilvnyc';
            const contentX = -826;
            const contentWidth = 2360;

            const now = new Date();
            now.setSeconds(0, 0);
            const colorDataUp = dataGenerator.generateColorsBackward(
                now, dataGenerator.msPerHour, numPoints, 120.0, seed,
            );
            let min = Infinity;
            let max = -Infinity;
            for (const point of colorDataUp) {
                min = Math.min(min, point.value);
                max = Math.max(max, point.value);
            }
            const mid = min + (max - min) * 0.5;

            colorSeriesUp.modelMapper.model.appendNamedRowData(colorDataUp);

            const colorDataDown = dataGenerator.generateColorsBackward(
                now, dataGenerator.msPerHour, numPoints, 80.0, seed,
            );

            colorSeriesDown.modelMapper.model.appendNamedRowData(colorDataDown);

            const colorDataArea = dataGenerator.generateColorsBackward(
                now, dataGenerator.msPerHour, numPoints, 100.0, seed,
            );
            colorSeriesArea.modelMapper.model.appendNamedRowData(colorDataArea);

            colorSeriesHist.modelMapper.model.appendNamedRowData(colorDataUp);
            colorSeriesHist.histogramAppearance.baseValue = mid

            colorSeriesBase.modelMapper.model.appendNamedRowData(colorDataUp);
            colorSeriesBase.areaAppearance.baseValue = mid

            let lastTimeAxisWidth = timeAxis.width;
            timeAxis.widthChanged.connect(() => {
                if (lastTimeAxisWidth > 0)
                    return;
                lastTimeAxisWidth = timeAxis.width;
                // width should be set first to avoid time boundary fix
                timeAxis.contentWidth = contentWidth;
                timeAxis.contentX = contentX;
                topAxis.autoScale.scale(false);
                middleAxis.autoScale.scale(false);
                bottomAxis.autoScale.scale(false);
            });

            timeAxis.visibleLogicalRangeChanged.connect(alignAllNGons);
            topAxis.visibleLogicalRangeChanged.connect(alignAllNGons);
            topAxis.heightChanged.connect(alignAllNGons);
        }

        ZoomHandler {
            parent: topPane
            timeAxis: timeAxis
            valueAxis: topAxis
        }
        PanHandler {
            parent: topPane
            timeAxis: timeAxis
            valueAxis: topAxis
        }

        ZoomHandler {
            parent: middlePane
            timeAxis: timeAxis
            valueAxis: middleAxis
        }
        PanHandler {
            parent: middlePane
            timeAxis: timeAxis
            valueAxis: middleAxis
        }

        ZoomHandler {
            parent: bottomPane
            timeAxis: timeAxis
            valueAxis: bottomAxis
        }
        PanHandler {
            parent: bottomPane
            timeAxis: timeAxis
            valueAxis: bottomAxis
        }

        Item {}
        TimeAxis {
            id: timeAxis
            ticksAlignment: Qt.AlignBottom
            Layout.fillWidth: true
            barSpacing: 8
            rightOffset: 2
            TimeBoundary on contentX {
                timeAxis: timeAxis
            }
        }

        Item {
            Layout.fillHeight: true
            Layout.preferredWidth: Math.max(
                topAxis.width,
                middleAxis.width,
                bottomAxis.width,
            )
            ValueAxis {
                id: topAxis
                y: topPane.y
                height: topPane.height
                ticksAlignment: Qt.AlignRight
                drawBorder: false
                drawTicks: false
                ValueBoundary on contentY {
                    valueAxis: topAxis
                }
            }
            ValueAxis {
                id: middleAxis
                y: middlePane.y
                height: middlePane.height
                ticksAlignment: Qt.AlignRight
                ValueBoundary on contentY {
                    valueAxis: middleAxis
                }
            }
            ValueAxis {
                id: bottomAxis
                y: bottomPane.y
                height: bottomPane.height
                ticksAlignment: Qt.AlignRight
                drawBorder: false
                ValueBoundary on contentY {
                    valueAxis: bottomAxis
                }
            }
        }
        SplitView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            orientation: Qt.Vertical
            handle: SplitViewHandle {}
            Item {
                id: topPane
                SplitView.minimumHeight: 120
                SplitView.fillHeight: true
                GridLines {
                    anchors.fill: parent
                    axes: [topAxis]
                }
                ColorSeries {
                    id: colorSeriesUp
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: topAxis
                    representation: ColorSeries.Line
                    lineAppearance {
                        strokeWidth: 2
                        smoothColors: true
                    }
                }
                NGons {
                    id: fiveGons
                    anchors.fill: parent
                    sideCount: 5
                    cornerRadius: 1
                    fillColors: ['black']
                    strokeColor: 'white'
                    strokeWidth: 1
                    coordinates: []
                }
                ValueSeries {
                    id: colorSeriesArea
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: topAxis
                    representation: ColorSeries.Area
                    areaAppearance {
                        strokeColor: 'white'
                        topColor: '#55222222'
                        baseColor: '#33bbbbbb'
                        strokeWidth: 2
                        strokeConfiguration {
                            dashPattern: [10, 3, 1, 3]
                        }
                    }
                }
                ColorSeries {
                    id: colorSeriesDown
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: topAxis
                    representation: ColorSeries.Line
                    lineAppearance {
                        strokeWidth: 5
                        smoothColors: true
                        stepped: false
                    }
                }
                NGons {
                    id: threeGons
                    anchors.fill: parent
                    sideCount: 3
                    cornerRadius: 3
                    fillColors: ['black']
                    strokeColor: 'white'
                    strokeWidth: 1
                    coordinates: []
                }
            }
            Item {
                id: middlePane
                SplitView.minimumHeight: 100
                GridLines {
                    anchors.fill: parent
                    axes: [timeAxis]
                }
                ColorSeries {
                    id: colorSeriesHist
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: middleAxis
                    representation: ColorSeries.Histogram
                    histogramAppearance {
                        cornerRadius: 10
                        barWidth: 0.85
                        drawStroke: false
                        strokeColor: 'white'
                        strokeWidth: 1
                        strokeConfiguration {
                            dashPattern: [2, 2]
                        }
                    }
                }
            }
            Item {
                id: bottomPane
                SplitView.minimumHeight: 50
                GridLines {
                    anchors.fill: parent
                    axes: [timeAxis, bottomAxis]
                }
                ColorSeries {
                    id: colorSeriesBase
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: bottomAxis
                    representation: ColorSeries.Area
                    areaAppearance {
                        drawStroke: true
                        strokeWidth: 3
                        //stepped: true
                        smoothColors: true
                        strokeColor: '#555'
                        bottomStrokeColor: 'white'
                        strokeConfiguration {
                            //dashPattern: [1, 2]
                            //capStyle: Qt.RoundCap
                            //joinStyle: Qt.RoundJoin
                        }
                    }
                }
            }
        }
    }
}
