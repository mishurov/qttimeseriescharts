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

    Component.onCompleted: {
        const now = new Date();
        now.setSeconds(0, 0);
        const numItems = 220;
        const startValue = 120.0;
        const seed = 'acvvaa';
        const bandOffset = 15;
        const { candleData, volumeData } = dataGenerator.generateCandlesBackward(
            now, dataGenerator.msPerHour, numItems, startValue, seed,
        );
        const bandData = candleData.map((cnd, index) => {
            const lower = cnd.low - bandOffset;
            const upper = cnd.high + bandOffset;
            return { dateTime: cnd.dateTime, upper: upper, lower: lower };
        });

        ohlcSeries.modelMapper.model.appendNamedRowData(candleData);
        volumeSeries.modelMapper.model.appendNamedRowData(volumeData);
        bandSeries.modelMapper.model.appendNamedRowData(bandData);

        let lastTimeAxisWidth = timeAxis.width;
        timeAxis.widthChanged.connect(() => {
            if (lastTimeAxisWidth > 0)
                return;
            lastTimeAxisWidth = timeAxis.width;
            valueAxis.autoScale.scale(false);
            volumeAxis.autoScale.scale(false);
        });
    }

    PanHandler {
        parent: pane
        timeAxis: timeAxis
        valueAxis: valueAxis
    }
    ZoomHandler {
        parent: pane
        timeAxis: timeAxis
        valueAxis: valueAxis
    }
    GridLayout {
        anchors.fill: parent
        columns: 3
        rowSpacing: 0
        columnSpacing: 0
        ValueAxis {
            id: volumeAxis
            Layout.alignment: Qt.AlignBottom
            Layout.preferredHeight: parent.height * 0.5
            ticksAlignment: Qt.AlignRight
            ticksColor: '#4e888888'
            gridLinesColor: ticksColor
            drawBorder: false
            font.pixelSize: 10
            labelDecimalPlaces: 0
            autoScale {
                enabled: true
            }
        }
        Item {
            id: pane
            Layout.fillWidth: true
            Layout.fillHeight: true

            CrosshairsHandler {
                verticalCrosshair: verticalCrosshair
                horizontalCrosshair: horizontalCrosshair
                timeAxis: timeAxis
                valueAxis: valueAxis
                secondaryValueAxis: volumeAxis
                parentToAssign: parent.parent.parent
            }
            GridLines {
                anchors.fill: parent
                axes: [
                    volumeAxis,
                    timeAxis,
                    valueAxis,
                ]
            }
            ColorSeries {
                id: volumeSeries
                y: volumeAxis.y
                height: volumeAxis.height
                width: parent.width
                timeAxis: timeAxis
                valueAxis: volumeAxis
                histogramAppearance {
                    barWidth: 0.92
                }
            }
            BandSeries {
                id: bandSeries
                anchors.fill: parent
                timeAxis: timeAxis
                valueAxis: valueAxis
                areaAppearance {
                    strokeWidth: 1
                    strokeColor: '#0d6ddb';
                    topColor: '#660d6ddb';
                    baseColor: '#220d6ddb';
                    strokeConfiguration {
                        dashPattern: [2, 2]
                    }
                }
            }
            OhlcSeries {
                id: ohlcSeries
                anchors.fill: parent
                timeAxis: timeAxis
                valueAxis: valueAxis
            }
        }
        ValueAxis {
            id: valueAxis
            Layout.fillHeight: true
            ticksAlignment: Qt.AlignLeft
            ticksWidth: 1.4
            gridLinesWidth: ticksWidth
            ticksColor: '#77888888'
            gridLinesColor: ticksColor
            drawBorder: false
            autoScale {
                marginTop: 0.1
                marginBottom: 0.1
                enabled: true
            }
            ValueBoundary on contentY {
                valueAxis: valueAxis
            }
        }
        Item {}
        TimeAxis {
            id: timeAxis
            Layout.fillWidth: true
            ticksAlignment: Qt.AlignTop
            ticksWidth: 1.4
            gridLinesWidth: ticksWidth
            ticksColor: '#77888888'
            gridLinesColor: ticksColor
            drawBorder: false
            barSpacing: 6
            TimeBoundary on contentX {
                timeAxis: timeAxis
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
