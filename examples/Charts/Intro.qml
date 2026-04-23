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

        Component.onCompleted: {
            const now = new Date();
            now.setSeconds(0, 0);
            const { candleData, volumeData } = dataGenerator.generateCandlesBackward(
                now, dataGenerator.msPerHour, 215, 120.0, 'ukzbs',
            );
            ohlcSeries.modelMapper.model.appendNamedRowData(candleData);
            volumeSeries.modelMapper.model.appendNamedRowData(volumeData);

            const sma1Data = dataGenerator.simpleMovingAverage(candleData, 9);
            sma1Series.modelMapper.model.appendNamedRowData(sma1Data);

            const sma2Data = dataGenerator.simpleMovingAverage(candleData, 20);
            sma2Series.modelMapper.model.appendNamedRowData(sma2Data);

            const { macdData, signalData, histogramData } = dataGenerator.macd(candleData)
            histogramSeries.modelMapper.model.appendNamedRowData(histogramData);
            macdSeries.modelMapper.model.appendNamedRowData(macdData);
            signalSeries.modelMapper.model.appendNamedRowData(signalData);
        }

        SplitView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            orientation: Qt.Vertical

            handle: SplitViewHandle {}

            Item {
                id: main
                SplitView.minimumHeight: 120
                SplitView.fillHeight: true

                FlickablePane {
                    id: mainFlick
                    timeAxis: timeAxis
                    valueAxis: valueAxis
                }

                CrosshairsHandler{
                    verticalCrosshair: verticalCrosshair
                    horizontalCrosshair: horizontalCrosshair
                    valueAxis: valueAxis
                    timeAxis: timeAxis
                }

                GridLines {
                    anchors.fill: parent
                    axes: [timeAxis, valueAxis]
                }
                ColorSeries {
                    id: volumeSeries
                    height: parent.height * 0.5
                    width: parent.width
                    anchors.bottom: parent.bottom
                    timeAxis: timeAxis
                    valueAxis: volumeAxis
                    histogramAppearance {
                        barWidth: 0.7
                        cornerRadius: 3
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 1000
                    }
                }
                OhlcSeries {
                    id: ohlcSeries
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: valueAxis
                    candlestickAppearance {
                        cornerRadius: 3
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 800
                    }
                }
                ValueSeries {
                    id: sma1Series
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: valueAxis
                    lineAppearance {
                        strokeColor: '#fc7b03'
                        strokeWidth: 1.25
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 400
                    }
                }
                ValueSeries {
                    id: sma2Series
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: valueAxis
                    lineAppearance {
                        strokeColor: '#06bf88'
                        strokeWidth: 1.25
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 200
                    }
                }
            }
            Item {
                id: pane
                SplitView.minimumHeight: 75
                SplitView.preferredHeight: 135

                FlickablePane {
                    timeAxis: timeAxis
                    valueAxis: paneAxis
                }

                CrosshairsHandler {
                    verticalCrosshair: verticalCrosshair
                    horizontalCrosshair: horizontalCrosshair
                    valueAxis: paneAxis
                    timeAxis: timeAxis
                }

                GridLines {
                    anchors.fill: parent
                    axes: [timeAxis, paneAxis]
                }
                ColorSeries {
                    id: histogramSeries
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: paneAxis
                    histogramAppearance {
                        baseValue: 0
                        barWidth: 0.95
                        cornerRadius: 3
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 800
                    }
                }
                ValueSeries {
                    id: macdSeries
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: paneAxis
                    lineAppearance {
                        strokeColor: '#e6023b'
                        strokeWidth: 2
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 400
                    }
                }
                ValueSeries {
                    id: signalSeries
                    anchors.fill: parent
                    timeAxis: timeAxis
                    valueAxis: paneAxis
                    lineAppearance {
                        strokeColor: '#1a64ed'
                        strokeWidth: 2
                    }
                    autoScaleAnimation {
                        enabled: true
                        duration: 200
                    }
                }
            }
        }

        Item {
            Layout.fillHeight: true
            Layout.preferredWidth: Math.max(valueAxis.width, paneAxis.width)

            ValueAxis {
                id: valueAxis
                y: main.y
                height: main.height
                ticksAlignment: Qt.AlignLeft
                tickSpacing: 10
                visibleLogicalMin: 100.0
                visibleLogicalMax: 150.0
                autoScale {
                    enabled: true
                    animation {
                        enabled: true
                    }
                }
                ZoomHandler {
                    timeAxis: parent
                    valueAxis: parent
                }
            }
            ValueAxis {
                id: volumeAxis
                anchors.bottom: valueAxis.bottom
                height: main.height * 0.5
                ticksAlignment: Qt.AlignLeft
                opacity: 0
                tickSpacing: 50
                autoScale {
                    enabled: true
                    animation {
                        enabled: true
                    }
                }
            }
            ValueAxis {
                id: paneAxis
                y: pane.y
                height: pane.height
                ticksAlignment: Qt.AlignLeft
                tickSpacing: 10
                autoScale {
                    enabled: true
                    animation {
                        enabled: true
                    }
                }
                ZoomHandler {
                    timeAxis: parent
                    valueAxis: parent
                }
            }
        }

        TimeAxis {
            id: timeAxis
            ticksAlignment: Qt.AlignTop
            tickSpacing: 50
            Layout.fillWidth: true
            barSpacing: 10
            minBarSpacing: 5
            rightOffset: 2
        }
    }
    OhlcPriceLine {
        id: valueLine
        ohlcSeries: ohlcSeries
        timeAxis: timeAxis
        valueAxis: valueAxis
        cornerRadius: 3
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
