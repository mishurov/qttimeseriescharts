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

    function append() {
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
        ohlcMapper.model.appendNamedRowData(candleData);
        colorMapper.model.appendNamedRowData(volumeData);
    }

    function prepend() {
        const addCount = 10;
        const ohlcMapper = ohlcSeries.modelMapper;
        const colorMapper = volumeSeries.modelMapper;
        let close = 120;
        let dateTime;
        if (ohlcMapper.size()) {
            close = ohlcMapper.close(0);
            dateTime = ohlcMapper.dateTime(0);
        } else if (colorMapper.size()) {
            dateTime = colorMapper.dateTime(0);
        } else {
            dateTime = new Date();
            dateTime.setSeconds(0, 0);
        }
        seedCounter++;
        const {candleData, volumeData} = dataGenerator.generateCandlesBackward(
            dateTime, dataGenerator.msPerHour, addCount, close,
            'Prepend: ' + seedCounter.toString());
        ohlcMapper.model.prependNamedRowData(candleData);
        colorMapper.model.prependNamedRowData(volumeData);
    }

    function insert() {
        const addCount = 10;
        const ohlcSize = ohlcSeries.modelMapper.size();
        if (ohlcSize < 2)
            return;
        let index1 = 0;
        let index2 = 1;
        if (ohlcSize > 2) {
            index1 = Math.floor(ohlcSize / 2);
            index2 = index1 + 1;
        }
        const timestamp1 = ohlcSeries.modelMapper.dateTime(index1).getTime();
        const timestamp2 = ohlcSeries.modelMapper.dateTime(index2).getTime();
        const delta = timestamp2 - timestamp1;
        const interval = Math.floor(delta / (addCount + 2));
        const close = ohlcSeries.modelMapper.close(index1);
        seedCounter++;
        const {candleData, volumeData} = dataGenerator.generateCandlesForward(
            new Date(timestamp1 + interval), interval, addCount, close,
            'Insert: ' + seedCounter.toString());
        ohlcSeries.modelMapper.model.insertNamedRowData(index2, candleData);
        volumeSeries.modelMapper.model.insertNamedRowData(index2, volumeData);
    }

    function clear() {
        dataGenerator.stopSimulation();
        const ohlcMapper = ohlcSeries.modelMapper;
        const colorMapper = volumeSeries.modelMapper;
        const removeCount = ohlcMapper.size();
        ohlcMapper.model.clearRows();
        colorMapper.model.clearRows();
    }

    function toggleSimulation() {
        if (dataGenerator.running) {
            dataGenerator.stopSimulation();
            return;
        }
        dataGenerator.startSimulation(
            ohlcSeries.modelMapper,
            volumeSeries.modelMapper,
        );
    }

    Component.onCompleted: {
        appendDataButton.clicked.connect(append);
        prependDataButton.clicked.connect(prepend);
        insertDataButton.clicked.connect(insert);
        clearDataButton.clicked.connect(clear);
        toggleSimulationButton.clicked.connect(toggleSimulation);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: appendDataButton.height

            RowLayout {
                RoundButton {
                    id: appendDataButton
                    text: "Append data"
                }
                RoundButton {
                    id: prependDataButton
                    text: "Prepend data"
                }
                RoundButton {
                    id: insertDataButton
                    text: "Insert data"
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
                            baseValue: 0
                            barWidth: 0.92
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
