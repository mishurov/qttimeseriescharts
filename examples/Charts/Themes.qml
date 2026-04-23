// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts
import QtTimeSeriesCharts
import './Auxiliary'

Item {
    width: parent.width
    height: 390

    DataGenerator { id: dataGenerator }

    PanHandler {
        parent: darkPane
        timeAxis: darkTimeAxis
        valueAxis: darkValueAxis
    }
    ZoomHandler {
        parent: darkPane
        timeAxis: darkTimeAxis
        valueAxis: darkValueAxis
    }

    PanHandler {
        parent: lightPane
        timeAxis: lightTimeAxis
        valueAxis: lightValueAxis
    }
    ZoomHandler {
        parent: lightPane
        timeAxis: lightTimeAxis
        valueAxis: lightValueAxis
    }

    PanHandler {
        parent: bottomPane
        timeAxis: bottomTimeAxis
        valueAxis: bottomValueAxis
    }
    ZoomHandler {
        parent: bottomPane
        timeAxis: bottomTimeAxis
        valueAxis: bottomValueAxis
    }

    GridLayout {
        anchors.fill: parent
        columns: 2
        rowSpacing: 10
        columnSpacing: 10
        Component.onCompleted: {
            const now = new Date();
            now.setSeconds(0, 0);
            const { candleData } = dataGenerator.generateCandlesBackward(
                now, dataGenerator.msPerHour, 75, 120.0, 'zdfdfsa',
            );
            darkOhlcSeries.modelMapper.model.appendNamedRowData(candleData);
            lightOhlcSeries.modelMapper.model.appendNamedRowData(candleData);
            bottomOhlcSeries.modelMapper.model.appendNamedRowData(candleData);
            let lastTimeAxisWidth = darkTimeAxis.width;
            darkTimeAxis.widthChanged.connect(() => {
                if (lastTimeAxisWidth > 0)
                    return;
                lastTimeAxisWidth = darkTimeAxis.width;
                darkValueAxis.autoScale.scale(false);
                lightValueAxis.autoScale.scale(false);
                bottomValueAxis.autoScale.scale(false);
            });
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: '#333'
            radius: 5
            GridLayout {
                anchors.fill: parent
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Item {
                    id: darkPane
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    CrosshairsHandler {
                        verticalCrosshair: verticalCrosshair
                        horizontalCrosshair: horizontalCrosshair
                        timeAxis: darkTimeAxis
                        valueAxis: darkValueAxis
                        parentToAssign: parent.parent.parent
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [darkTimeAxis, darkValueAxis]
                    }
                    OhlcSeries {
                        id: darkOhlcSeries
                        anchors.fill: parent
                        timeAxis: darkTimeAxis
                        valueAxis: darkValueAxis
                        candlestickAppearance {
                            bodyUpColor: '#ebc807'
                            wickUpColor: candlestickAppearance.bodyUpColor
                            bodyDownColor: '#eb5b07'
                            wickDownColor: candlestickAppearance.bodyDownColor
                        }
                    }
                }
                ValueAxis {
                    id: darkValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    tickLabelsColor: '#bbb'
                    ValueBoundary on contentY {
                        valueAxis: darkValueAxis
                    }
                }
                TimeAxis {
                    id: darkTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    tickLabelsColor: darkValueAxis.tickLabelsColor
                    gridLinesColor: '#eb5b07'
                    TimeBoundary on contentX {
                        timeAxis: darkTimeAxis
                    }
                }
            }
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: '#bbb'
            radius: 5
            GridLayout {
                anchors.fill: parent
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Item {
                    id: lightPane
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    CrosshairsHandler {
                        verticalCrosshair: verticalCrosshair
                        horizontalCrosshair: horizontalCrosshair
                        timeAxis: lightTimeAxis
                        valueAxis: lightValueAxis
                        parentToAssign: parent.parent.parent
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [lightTimeAxis, lightValueAxis]
                    }
                    OhlcSeries {
                        id: lightOhlcSeries
                        anchors.fill: parent
                        timeAxis: lightTimeAxis
                        valueAxis: lightValueAxis
                        candlestickAppearance {
                            bodyUpColor: '#0f52fa'
                            //bodyUpColor: '#0f7d23'
                            wickUpColor: candlestickAppearance.bodyUpColor
                            bodyDownColor: '#c414b6'
                            //bodyDownColor: '#cf180a'
                            wickDownColor: candlestickAppearance.bodyDownColor
                        }
                    }
                }
                ValueAxis {
                    id: lightValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    tickLabelsColor: 'black'
                    gridLinesColor: '#0f52fa'
                    ValueBoundary on contentY {
                        valueAxis: lightValueAxis
                    }
                }
                TimeAxis {
                    id: lightTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    tickLabelsColor: lightValueAxis.tickLabelsColor
                    TimeBoundary on contentX {
                        timeAxis: lightTimeAxis
                    }
                }
            }
        }
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.columnSpan: 2
            GridLayout {
                anchors.fill: parent
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Item {
                    id: bottomPane
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    CrosshairsHandler {
                        verticalCrosshair: verticalCrosshair
                        horizontalCrosshair: horizontalCrosshair
                        timeAxis: bottomTimeAxis
                        valueAxis: bottomValueAxis
                        parentToAssign: parent.parent.parent
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [bottomTimeAxis, bottomValueAxis]
                    }
                    OhlcSeries {
                        id: bottomOhlcSeries
                        anchors.fill: parent
                        timeAxis: bottomTimeAxis
                        valueAxis: bottomValueAxis
                        candlestickAppearance {
                            cornerRadius: 4
                            drawStroke: true
                            drawBodies: false
                            bodyWidth: 0.75
                            strokeUpColor: candlestickAppearance.bodyUpColor
                            strokeDownColor: candlestickAppearance.bodyDownColor
                            wickStrokeConfiguration {
                                width: 4
                                capStyle: Qt.RoundCap
                            }
                            strokeConfiguration {
                                width: 2
                                dashPattern: [1, 1]
                            }
                        }
                    }
                }
                ValueAxis {
                    id: bottomValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    ticksLength: 10
                    ticksColor: '#636363'
                    ticksWidth: 4
                    ticksCapStyle: Qt.RoundCap
                    gridLinesWidth: ticksWidth
                    borderWidth: ticksWidth
                    borderColor: ticksColor
                    borderCapStyle: Qt.RoundCap
                    font.pixelSize: 14
                    font.bold: true
                    maximumWidth: 100
                    ValueBoundary on contentY {
                        valueAxis: bottomValueAxis
                    }
                }
                TimeAxis {
                    id: bottomTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    ticksLength: bottomValueAxis.ticksLength
                    ticksColor: bottomValueAxis.ticksColor
                    ticksWidth: bottomValueAxis.ticksWidth
                    ticksCapStyle: Qt.RoundCap
                    borderColor: ticksColor
                    borderWidth: ticksWidth
                    borderCapStyle: Qt.RoundCap
                    font.pixelSize: bottomValueAxis.font.pixelSize
                    barSpacing: 25
                    TimeBoundary on contentX {
                        timeAxis: bottomTimeAxis
                    }
                }
            }
        }
    }
    AxisLine {
        id: horizontalCrosshair
        orientation: Qt.Horizontal
        cornerRadius: 3
    }
    AxisLine {
        id: verticalCrosshair
        orientation: Qt.Vertical
        cornerRadius: 3
    }
}
