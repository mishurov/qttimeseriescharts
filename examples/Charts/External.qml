// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QtTimeSeriesCharts
import QtTimeSeriesChartsExamples
import './Auxiliary'

Item {
    width: parent.width
    height: 390
    property int seedCounter: 0
    property int startRightOffset: 4

    DataGenerator { id: dataGenerator }

    Component.onCompleted: {
        Backend.setOhlcModel(ohlcSeries.modelMapper.model);
        Backend.setVolumeModel(volumeSeries.modelMapper.model);
        Backend.setVolumeUpColor(dataGenerator.upColor);
        Backend.setVolumeDownColor(dataGenerator.downColor);
        toggleSimulationButton.clicked.connect(Backend.toggleSimulation);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: toggleSimulationButton.height

            RowLayout {
                RoundButton {
                    id: toggleSimulationButton
                    text: (
                        Backend.simulating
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

    Material.theme: Material.Dark
    Material.accent: Material.BlueGrey
}
