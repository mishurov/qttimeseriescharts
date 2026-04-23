// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts
import QtTimeSeriesCharts
import './Auxiliary'

Item {
    width: parent.width
    height: 400

    DataGenerator { id: dataGenerator }

    function generatePair(now, numItems, startValue, seed, valueOffset) {
        const colorData = dataGenerator.generateColorsBackward(
            now, dataGenerator.msPerHour, numItems, startValue, seed,
        );
        const valueData1 = [];
        const valueData2 = colorData.map(c => {
            const dateTime = c.dateTime;
            const value = c.value;
            const bottomValue = value - valueOffset;
            valueData1.push({dateTime: dateTime, value: value});
            return {dateTime: dateTime, value: bottomValue};

        })
        return [ valueData1, valueData2 ];
    }

    Component.onCompleted: {
        const now = new Date();
        now.setSeconds(0, 0);
        const numItems = 100;
        const startValue = 190;
        const valueOffset = 40;

        const [ topLeftValueData1, topLeftValueData2 ] = generatePair(
            now, numItems, startValue, 'klsse1', valueOffset,
        );
        topLeftAreaSeries1.modelMapper.model.appendNamedRowData(topLeftValueData1);
        topLeftAreaSeries2.modelMapper.model.appendNamedRowData(topLeftValueData2);

        const [ topRightValueData1, topRightValueData2 ] = generatePair(
            now, numItems, startValue, 'klslfea2a', valueOffset,
        );
        topRightAreaSeries1.modelMapper.model.appendNamedRowData(topRightValueData1);
        topRightAreaSeries2.modelMapper.model.appendNamedRowData(topRightValueData2);

        const [ bottomLeftValueData1, bottomLeftValueData2 ] = generatePair(
            now, numItems, startValue, 'zslfee3', valueOffset,
        );
        bottomLeftAreaSeries1.modelMapper.model.appendNamedRowData(bottomLeftValueData1);
        bottomLeftAreaSeries2.modelMapper.model.appendNamedRowData(bottomLeftValueData2);

        const [ bottomRightValueData1, bottomRightValueData2 ] = generatePair(
            now, numItems, startValue, 'fflfee4', valueOffset,
        );
        bottomRightAreaSeries1.modelMapper.model.appendNamedRowData(bottomRightValueData1);
        bottomRightAreaSeries2.modelMapper.model.appendNamedRowData(bottomRightValueData2);

        let lastTimeAxisWidth = leftTimeAxis.width;
        leftTimeAxis.widthChanged.connect(() => {
            if (lastTimeAxisWidth > 0)
                return;
            lastTimeAxisWidth = leftTimeAxis.width;
            topValueAxis.autoScale.scale(false);
            bottomValueAxis.autoScale.scale(false);
        });
    }

    PanHandler {
        parent: topLeftPane
        timeAxis: leftTimeAxis
        valueAxis: topValueAxis
    }
    ZoomHandler {
        parent: topLeftPane
        timeAxis: leftTimeAxis
        valueAxis: topValueAxis
    }

    PanHandler {
        parent: topRightPane
        timeAxis: rightTimeAxis
        valueAxis: topValueAxis
    }
    ZoomHandler {
        parent: topRightPane
        timeAxis: rightTimeAxis
        valueAxis: topValueAxis
    }

    PanHandler {
        parent: bottomLeftPane
        timeAxis: leftTimeAxis
        valueAxis: bottomValueAxis
    }
    ZoomHandler {
        parent: bottomLeftPane
        timeAxis: leftTimeAxis
        valueAxis: bottomValueAxis
    }

    PanHandler {
        parent: bottomRightPane
        timeAxis: rightTimeAxis
        valueAxis: bottomValueAxis
    }
    ZoomHandler {
        parent: bottomRightPane
        timeAxis: rightTimeAxis
        valueAxis: bottomValueAxis
    }

    GridLayout {
        anchors.fill: parent
        columns: 3
        columnSpacing: 0
        rowSpacing: 0
        property real preferredSemiWidth: (
            parent.width - Math.max(topValueAxis.width, bottomValueAxis.width)
        ) * 0.5
        property real preferredSemiHeight: (
            parent.height - Math.max(leftTimeAxis.height, rightTimeAxis.height)
        ) * 0.5
        Item {
            id: topLeftPane
            //Layout.preferredWidth: parent.preferredSemiWidth
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillWidth: true
            Layout.fillHeight: true

            CrosshairsHandler {
                verticalCrosshair: verticalCrosshair
                horizontalCrosshair: horizontalCrosshair
                timeAxis: leftTimeAxis
                valueAxis: topValueAxis
            }
            GridLines {
                anchors.fill: parent
                axes: [leftTimeAxis, topValueAxis]
            }
            ValueSeries {
                id: topLeftAreaSeries1
                anchors.fill: parent
                timeAxis: leftTimeAxis
                valueAxis: topValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
            ValueSeries {
                id: topLeftAreaSeries2
                anchors.fill: parent
                timeAxis: leftTimeAxis
                valueAxis: topValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
        }

        Item {
            id: topRightPane
            //Layout.fillWidth: parent.preferredSemiWidth
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillWidth: true
            Layout.fillHeight: true
            CrosshairsHandler {
                verticalCrosshair: verticalCrosshair
                horizontalCrosshair: horizontalCrosshair
                timeAxis: rightTimeAxis
                valueAxis: topValueAxis
            }
            GridLines {
                anchors.fill: parent
                axes: [rightTimeAxis, topValueAxis]
            }
            ValueSeries {
                id: topRightAreaSeries1
                anchors.fill: parent
                timeAxis: rightTimeAxis
                valueAxis: topValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
            ValueSeries {
                id: topRightAreaSeries2
                anchors.fill: parent
                timeAxis: rightTimeAxis
                valueAxis: topValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
        }
        ValueAxis {
            id: topValueAxis
            clip: true
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillHeight: true
            ticksAlignment: Qt.AlignLeft
            tickLabelFormatter: value => {
                return '$' + value.toFixed(1);
            }
            ValueBoundary on contentY {
                valueAxis: topValueAxis
            }
        }
        Item {
            id: bottomLeftPane
            //Layout.preferredWidth: parent.preferredSemiWidth
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillWidth: true
            Layout.fillHeight: true
            CrosshairsHandler {
                verticalCrosshair: verticalCrosshair
                horizontalCrosshair: horizontalCrosshair
                timeAxis: leftTimeAxis
                valueAxis: bottomValueAxis
            }
            GridLines {
                anchors.fill: parent
                axes: [leftTimeAxis, bottomValueAxis]
            }
            ValueSeries {
                id: bottomLeftAreaSeries1
                anchors.fill: parent
                timeAxis: leftTimeAxis
                valueAxis: bottomValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
            ValueSeries {
                id: bottomLeftAreaSeries2
                anchors.fill: parent
                timeAxis: leftTimeAxis
                valueAxis: bottomValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
        }
        Item {
            id: bottomRightPane
            //Layout.preferredWidth: parent.preferredSemiWidth
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillWidth: true
            Layout.fillHeight: true
            GridLines {
                anchors.fill: parent
                axes: [rightTimeAxis, bottomValueAxis]
            }
            CrosshairsHandler {
                verticalCrosshair: verticalCrosshair
                horizontalCrosshair: horizontalCrosshair
                timeAxis: rightTimeAxis
                valueAxis: bottomValueAxis
            }
            ValueSeries {
                id: bottomRightAreaSeries1
                anchors.fill: parent
                timeAxis: rightTimeAxis
                valueAxis: bottomValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
            ValueSeries {
                id: bottomRightAreaSeries2
                anchors.fill: parent
                timeAxis: rightTimeAxis
                valueAxis: bottomValueAxis
                representation: ValueSeries.Area
                areaAppearance {
                }
            }
        }
        ValueAxis {
            id: bottomValueAxis
            clip: true
            //Layout.preferredHeight: parent.preferredSemiHeight
            Layout.fillHeight: true
            ticksAlignment: Qt.AlignLeft
            ValueBoundary on contentY {
                valueAxis: bottomValueAxis
            }
        }
        TimeAxis {
            id: leftTimeAxis
            clip: true
            //Layout.preferredWidth: parent.preferredSemiWidth
            Layout.fillWidth: true
            ticksAlignment: Qt.AlignTop
            tickLabelFormatter: (timestamp, type, localeName) => {
                const locale = Qt.locale(localeName ?? '');
                const dateTime = new Date(timestamp * 1000);
                const offset = dateTime.getTimezoneOffset();
                dateTime.setMinutes(dateTime.getMinutes() + offset);
                const dayOfWeek = dateTime.toLocaleDateString(locale, 'ddd');
                const dateString = dateTime.toLocaleDateString(locale, 'dd MMM');
                const timeString = dateTime.toLocaleTimeString(locale, 'h:mm');
                if (type == undefined)
                    return dateString + ' ' + dayOfWeek + ' ' + timeString;
                const dateTimeString = type < 4
                    ? '*' + dateString
                    : '+' + timeString + ' ' + dayOfWeek;
                return dateTimeString;
            }
            TimeBoundary on contentX {
                timeAxis: leftTimeAxis
            }
            barSpacing: 8
        }
        TimeAxis {
            id: rightTimeAxis
            clip: true
            //Layout.preferredWidth: parent.preferredSemiWidth
            Layout.fillWidth: true
            ticksAlignment: Qt.AlignTop
            barSpacing: 8
            TimeBoundary on contentX {
                timeAxis: rightTimeAxis
            }
        }
    }
    ConstantLine {
        orientation: Qt.Horizontal
        color: '#888'
        dashPattern: [2, 2]
        width: parent.width
        height: 1
        y: bottomValueAxis.y - 1
    }
    ConstantLine {
        orientation: Qt.Vertical
        color: '#888'
        dashPattern: [2, 2]
        width: 1
        height: parent.height
        x: rightTimeAxis.x - 1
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
