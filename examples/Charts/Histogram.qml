// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtTimeSeriesCharts
import './Auxiliary'

Item {
    width: parent.width
    height: 390

    DataGenerator { id: dataGenerator }

    anchors.fill: parent

    Component.onCompleted: {
        const now = new Date();
        now.setSeconds(0, 0);
        const numItems = 75;
        const startValue = 120.0;
        const seed = 'dfxzesuu';
        const valuesOffset = 35;
        const colorData = dataGenerator.generateColorsBackward(
            now, dataGenerator.msPerHour, numItems, startValue, seed,
        );
        const topValueData = [];
        const bottomValueData = [];
        const topColorData = [];
        const bottomColorData = [];
        let bottomMax = -Infinity;
        let bottomMin = Infinity;
        const valueData = colorData.map((clr, index) => {
            const dateTime = clr.dateTime;
            const value = clr.value;
            const color = clr.color;
            const topValue = value + valuesOffset;
            const bottomValue = value - valuesOffset;
            bottomMax = Math.max(bottomMax, bottomValue);
            bottomMin = Math.min(bottomMin, bottomValue);
            topColorData.push({ dateTime: dateTime, value: topValue, color: color });
            bottomColorData.push({ dateTime: dateTime, value: bottomValue, color: color });
            topValueData.push({ dateTime: dateTime, value: topValue });
            bottomValueData.push({ dateTime: dateTime, value: bottomValue });
            return { dateTime: dateTime, value: value };
        });

        const bottomMid = (bottomMax - bottomMin) * 0.5 + bottomMin;

        histogramSeries1.modelMapper.model.appendNamedRowData(topValueData);
        histogramSeries2.modelMapper.model.appendNamedRowData(valueData);
        histogramSeries3.modelMapper.model.appendNamedRowData(bottomValueData);
        histogramSeries3.histogramAppearance.baseValue = bottomMid;

        areaSeries1.modelMapper.model.appendNamedRowData(topColorData);
        areaSeries2.modelMapper.model.appendNamedRowData(colorData);
        areaSeries3.modelMapper.model.appendNamedRowData(bottomColorData);
        areaSeries3.areaAppearance.baseValue = bottomMid;

        let lastTimeAxisWidth = leftTimeAxis.width;
        leftTimeAxis.widthChanged.connect(() => {
            if (lastTimeAxisWidth > 0)
                return;
            lastTimeAxisWidth = leftTimeAxis.width;
            leftValueAxis.autoScale.scale(false);
            rightValueAxis.autoScale.scale(false);
        });
    }

    PanHandler {
        parent: leftPane
        timeAxis: leftTimeAxis
        valueAxis: leftValueAxis
    }
    ZoomHandler {
        parent: leftPane
        timeAxis: leftTimeAxis
        valueAxis: leftValueAxis
        onActiveChanged: {
            if (active)
                leftNgon.opacity = 0;
        }
    }

    PanHandler {
        parent: rightPane
        timeAxis: rightTimeAxis
        valueAxis: rightValueAxis
    }
    ZoomHandler {
        parent: rightPane
        timeAxis: rightTimeAxis
        valueAxis: rightValueAxis
        onActiveChanged: {
            if (active)
                rightNgon.opacity = 0;
        }
    }
    RowLayout {
        anchors.fill: parent
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            GridLayout {
                anchors.fill: parent
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Item {
                    id: leftPane
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    CrosshairsHandler {
                        id: leftCross
                        verticalCrosshair: verticalCrosshair
                        horizontalCrosshair: horizontalCrosshair
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                        parentToAssign: parent.parent.parent
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [leftTimeAxis, leftValueAxis]
                    }
                    ValueSeries {
                        id: histogramSeries1
                        anchors.fill: parent
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                        representation: ValueSeries.Histogram
                        opacity: 0.75
                        histogramAppearance {
                            barWidth: 0.5
                            fillColor: '#aaa'
                            strokeConfiguration {
                                //joinStyle: Qt.MiterJoin
                            }
                        }
                    }
                    ValueSeries {
                        id: histogramSeries2
                        anchors.fill: parent
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                        representation: ValueSeries.Histogram
                        histogramAppearance {
                            fillColor: '#0036a7'
                            cornerRadius: 10
                            barWidth: 0.7
                            drawStroke: true
                            strokeColor: 'white'
                            strokeWidth: 1
                            strokeConfiguration {
                                dashPattern: [2, 2]
                                //joinStyle: Qt.RoundJoin
                                //capStyle: Qt.RoundCap
                            }
                        }
                    }
                    ValueSeries {
                        id: histogramSeries3
                        anchors.fill: parent
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                        representation: ValueSeries.Histogram
                        histogramAppearance {
                            fillColor: '#d62718'
                            barWidth: 0.925
                        }
                    }
                    NgonOnHover {
                        id: leftNgon
                        anchors.fill: parent
                        series: histogramSeries2
                        strokeWidth: 0
                        //strokeColor: 'black'
                        radiusMultiplier: 1.5
                        pointerPosition: leftCross.position
                        timeIndex: leftCross.timeIndex
                        hovered: leftCross.hovered
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                    }
                }
                ValueAxis {
                    id: leftValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    ValueBoundary on contentY {
                        valueAxis: leftValueAxis
                    }
                }
                TimeAxis {
                    id: leftTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    barSpacing: 15
                    TimeBoundary on contentX {
                        timeAxis: leftTimeAxis
                    }
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            GridLayout {
                anchors.fill: parent
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Item {
                    id: rightPane
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    CrosshairsHandler {
                        id:rightCross
                        verticalCrosshair: verticalCrosshair
                        horizontalCrosshair: horizontalCrosshair
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                        parentToAssign: parent.parent.parent
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [rightTimeAxis, rightValueAxis]
                    }
                    ColorSeries {
                        id: areaSeries1
                        anchors.fill: parent
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                        representation: ValueSeries.Histogram
                        opacity: 0.5
                        histogramAppearance {
                            strokeConfiguration {
                                width: 1
                                joinStyle: Qt.MiterJoin
                            }
                        }
                    }
                    ColorSeries {
                        id: areaSeries2
                        anchors.fill: parent
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                        representation: ValueSeries.Line
                        opacity: 1
                        lineAppearance {
                            strokeWidth: 5
                            smoothColors: true
                        }
                        areaAppearance {
                            strokeColor: 'white'
                            strokeWidth: 1
                            smoothColors: true
                            strokeConfiguration {
                                dashPattern: [4, 2]
                                //capStyle: Qt.RoundCap
                            }
                        }
                    }
                    ColorSeries {
                        id: areaSeries3
                        anchors.fill: parent
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                        representation: ValueSeries.Area
                        areaAppearance {
                            //baseValue: 80
                            //strokeColor: '#366fff'
                            strokeWidth: 3
                            topColor: '#aa1947e0'
                            baseColor: '#88495df5'
                            strokeColor: '#aaa'
                            bottomStrokeColor: '#777'
                        }
                    }
                    NgonOnHover {
                        id: rightNgon
                        anchors.fill: parent
                        series: areaSeries2
                        fillColors: dataColor ? [dataColor] : ['black'];
                        /*
                        fillColor: (
                            value >= areaSeries3.areaAppearance.baseValue
                            ? [areaSeries3.areaAppearance.strokeColor]
                            : [areaSeries3.areaAppearance.bottomStrokeColor]
                        )
                        */
                        strokeWidth: 0
                        //strokeColor: '#44ffffff'
                        radiusMultiplier: 1.75
                        cornerRadius: radiuses[0] * 0.25
                        pointerPosition: rightCross.position
                        timeIndex: rightCross.timeIndex
                        hovered: rightCross.hovered
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                    }
                    NgonOnHover {
                        id: rightNgon2
                        anchors.fill: parent
                        series: areaSeries3
                        fillColors: (
                            value >= areaSeries3.areaAppearance.baseValue
                            ? [areaSeries3.areaAppearance.strokeColor]
                            : [areaSeries3.areaAppearance.bottomStrokeColor]
                        )
                        strokeWidth: 1
                        strokeColor: '#ffffff'
                        sideCount: 3
                        cornerRadius: radiuses[0] * 0.25
                        radiusMultiplier: 1.75
                        pointerPosition: rightCross.position
                        timeIndex: rightCross.timeIndex
                        hovered: rightCross.hovered
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                    }
                }
                ValueAxis {
                    id: rightValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    ValueBoundary on contentY {
                        valueAxis: rightValueAxis
                    }
                }
                TimeAxis {
                    id: rightTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    barSpacing: 10
                    TimeBoundary on contentX {
                        timeAxis: rightTimeAxis
                    }
                }
            }
        }
    }
    AxisLine {
        id: horizontalCrosshair
        orientation: Qt.Horizontal
    }
    AxisLine {
        id: verticalCrosshair
        orientation: Qt.Vertical
    }
}
