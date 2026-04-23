// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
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
        addDataButton.clicked.connect(() => {
            const addCount = 10;
            const ohlcMapper = ohlcSeries.modelMapper;
            const colorMapper = volumeSeries.modelMapper;
            const ohlcRow = ohlcMapper.size() - 1;
            let close;
            let dateTime;
            if (ohlcRow >= 0) {
                close = ohlcMapper.close(ohlcRow);
                dateTime = ohlcMapper.dateTime(ohlcRow);
            } else {
                close = 120
                dateTime = new Date();
                dateTime.setSeconds(0, 0);
                timeAxis.rightOffset = startRightOffset;
            }
            dateTime = dataGenerator.addMinutes(dateTime, 1);
            seedCounter++;
            const {candleData, volumeData} = dataGenerator.generateCandlesForward(
                dateTime, dataGenerator.msPerMinute, addCount, close,
                'ssedcx' + seedCounter.toString());
            const currentOffset = timeAxis.rightOffset;
            timeAxis.rightOffset = currentOffset - addCount;
            ohlcMapper.model.appendNamedRowData(candleData);
            colorMapper.model.appendNamedRowData(volumeData);
            animationRightOffset.velocity = addCount * 3;
            behavourRightOffset.enabled = true;
            timeAxis.rightOffset = currentOffset;
            behavourRightOffset.enabled = false;
        });

        clearDataButton.clicked.connect(() => {
            dataGenerator.stopSimulation();
            const ohlcMapper = ohlcSeries.modelMapper;
            const colorMapper = volumeSeries.modelMapper;
            const removeCount = ohlcMapper.size();
            ohlcMapper.model.clearRows();
            colorMapper.model.clearRows();
            seedCounter = 0;
            animationRightOffset.velocity = removeCount * 2;
            behavourRightOffset.enabled = true;
            timeAxis.rightOffset = -removeCount;
            behavourRightOffset.enabled = false;
        });

        toggleSimulationButton.clicked.connect(() => {
            if (dataGenerator.running) {
                dataGenerator.stopSimulation();
                return;
            }
            dataGenerator.startSimulation(
                ohlcSeries.modelMapper,
                volumeSeries.modelMapper,
            );
        });
        dataGenerator.simulatedCandleBeforeAdd.connect(() => {
            timeAxis.rightOffset -= 1;
        });
        dataGenerator.simulatedCandleAfterAdd.connect(() => {
            animationRightOffset.velocity = 2;
            behavourRightOffset.enabled = true;
            timeAxis.rightOffset += 1;
            behavourRightOffset.enabled = false;
        });
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: addDataButton.height

            RowLayout {
                RoundButton {
                    id: addDataButton
                    text: "Add data"
                }
                RoundButton {
                    id: clearDataButton
                    text: "Clear data"
                }
                RoundButton {
                    id: toggleSimulationButton
                    text: (
                        dataGenerator.running
                        ? "Stop simulation"
                        : "Start simulation"
                    )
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
                    tickSpacing: 20
                    gridLinesColor: '#2a888888'
                    labelDecimalPlaces: 0
                    visibleLogicalMin: 0
                    visibleLogicalMax: 10000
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
                        behaviorAnimations: [
                            animationRightOffset,
                        ]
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
                    visibleLogicalMin: 100.0
                    visibleLogicalMax: 150.0
                    autoScale {
                        enabled: true
                        marginTop: 0.1
                        marginBottom: 0.1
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
                    rightOffset: parent.parent.parent.parent.startRightOffset
                    barSpacing: 10
                    Behavior on rightOffset {
                        id: behavourRightOffset
                        enabled: false
                        SmoothedAnimation {
                            id: animationRightOffset
                        }
                    }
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
                //cornerRadius: 3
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

    Material.theme: Material.Dark
    Material.accent: Material.BlueGrey
}
