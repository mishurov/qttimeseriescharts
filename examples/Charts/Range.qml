// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtTimeSeriesCharts
import './Auxiliary'

Item {
    width: parent.width
    height: 390
    property int seedCounter: 0
    property int startRightOffset: 4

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
        ohlcSeries.modelMapper.model.appendNamedRowData(candleData);
        volumeSeries.modelMapper.model.appendNamedRowData(volumeData);

        timeAxis.visibleLogicalRangeChanged.connect(() => {
            const from = timeAxis.visibleDateTimeMin;
            const to = timeAxis.visibleDateTimeMax;
            if (!isNaN(from)) {
                const offset = from.getTimezoneOffset();
                from.setMinutes(from.getMinutes() + offset);
            }
            if (!isNaN(to)) {
                const offset = to.getTimezoneOffset();
                to.setMinutes(to.getMinutes() + offset);
            }
            fromDateTime.dateTime = from;
            toDateTime.dateTime = to;
        });
    }

    MouseArea {
        anchors.fill: parent
        onClicked: forceActiveFocus()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: fromDateTime.height

            RowLayout {
                spacing: 10
                DateTimePicker {
                    id: fromDateTime
                    onEditingFinished: () => {
                        const offset = dateTime.getTimezoneOffset();
                        const newFrom = dateTime;
                        newFrom.setMinutes(newFrom.getMinutes() - offset);
                        timeAxis.visibleDateTimeMin = newFrom;
                    }
                }
                Rectangle {
                    height: 1
                    width: 10
                    color: '#77777777'
                }
                DateTimePicker {
                    id: toDateTime
                    onEditingFinished: () => {
                        const offset = dateTime.getTimezoneOffset();
                        const newTo = dateTime;
                        newTo.setMinutes(newTo.getMinutes() - offset);
                        timeAxis.visibleDateTimeMax = newTo;
                    }
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            GridLayout {
                anchors.fill: parent
                rows: 3
                rowSpacing: 0
                columnSpacing: 0
                ValueAxis {
                    id: volumeAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignRight
                    labelDecimalPlaces: 0
                    gridLinesColor: '#2a888888'
                    autoScale {
                        enabled: true
                        marginTop: 0.6
                        marginBottom: 0
                        animation {
                            enabled: true
                        }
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
                    ZoomHandler {
                        timeAxis: timeAxis
                        valueAxis: valueAxis
                    }
                    DragHandler {
                        target: null
                        onTranslationChanged: delta => {
                            timeAxis.contentX += delta.x;
                        }
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [timeAxis, valueAxis, volumeAxis]
                    }
                    ColorSeries {
                        id: volumeSeries
                        anchors.fill: parent
                        timeAxis: timeAxis
                        valueAxis: volumeAxis
                        dataResizeAnimation {
                            enabled: true
                            type: DataResizeAnimation.FadeAndScale
                        }
                        lastValueAnimation {
                            enabled: true
                        }
                        histogramAppearance {
                            barWidth: 0.92
                            baseValue: 0
                        }
                    }
                    OhlcSeries {
                        id: ohlcSeries
                        anchors.fill: parent
                        timeAxis: timeAxis
                        valueAxis: valueAxis
                        dataResizeAnimation {
                            enabled: true
                            type: DataResizeAnimation.FadeAndScale
                        }
                        lastValueAnimation {
                            enabled: true
                        }
                    }
                }
                ValueAxis {
                    id: valueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    autoScale {
                        enabled: true
                        animation {
                            enabled: true
                        }
                    }
                }
                TimeAxis {
                    id: timeAxis
                    Layout.fillWidth: true
                    Layout.row: 2
                    Layout.column: 1
                    ticksAlignment: Qt.AlignTop
                    clip: true
                    rightOffset: 2
                    barSpacing: 10
                    TimeBoundary on contentX {
                        timeAxis: timeAxis
                    }
                }
            }
            OhlcPriceLine {
                id: valueLine
                ohlcSeries: ohlcSeries
                timeAxis: timeAxis
                valueAxis: valueAxis
                secondaryValueAxis: volumeAxis
                dataGenerator: dataGenerator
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
    }
}
