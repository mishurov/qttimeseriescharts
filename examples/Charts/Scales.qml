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

    GridLayout {
        anchors.fill: parent
        columns: 2
        rowSpacing: 5
        columnSpacing: 5

        function findChild(obj, name) {
            for (const child of obj.children) {
                if (child.objectName == name)
                    return child;
                const result = findChild(child, name);
                if (result)
                    return result;
            }
            return undefined;
        }

        Component.onCompleted: {
            const valueAxes = [];
            const timeAxes = [];
            const panes = [];
            for (let i = 0; i < 4; i++) {
                const pane = findChild(charts.itemAt(i), 'pane');
                const valueAxis = findChild(charts.itemAt(i), 'valueAxis');
                const timeAxis = findChild(charts.itemAt(i), 'timeAxis');
                panes.push(pane);
                valueAxes.push(valueAxis);
                timeAxes.push(timeAxis);
            }
            const panHandlers = [panTL, panTR, panBL, panBR];
            const zoomHandlers = [zoomTL, zoomTR, zoomBL, zoomBR];
            for (let i = 0; i < 4; i++) {
                const panHandler = panHandlers[i];
                const zoomHandler = zoomHandlers[i];
                for (const handler of [panHandler, zoomHandler]) {
                    handler.parent = panes[i];
                    handler.valueAxes = valueAxes;
                    handler.timeAxes = timeAxes;
                }
            }
        }

        PanHandler { id: panTL }
        PanHandler { id: panTR }
        PanHandler { id: panBL }
        PanHandler { id: panBR }
        ZoomHandler { id: zoomTL }
        ZoomHandler { id: zoomTR }
        ZoomHandler { id: zoomBL }
        ZoomHandler { id: zoomBR }

        Repeater {
            id: charts
            model: [
                ValueAxis.Normal,
                ValueAxis.Logarithmic,
                ValueAxis.Percentage,
                ValueAxis.IndexedTo100,
            ]
            Item {
                required property int index
                required property var modelData
                //Layout.preferredWidth: parent.width * 0.5 - parent.columnSpacing * 0.5
                //Layout.preferredHeight: parent.height * 0.5 - parent.rowSpacing * 0.5
                Layout.fillWidth: true
                Layout.fillHeight: true

                GridLayout {
                    anchors.fill: parent
                    columns: 2
                    columnSpacing: 0
                    rowSpacing: 0
                    layoutDirection: parent.index % 2 ? Qt.RightToLeft : Qt.LeftToRight

                    Component.onCompleted: {
                        const now = new Date();
                        now.setSeconds(0, 0);
                        const colorData = dataGenerator.generateColorsBackward(
                            now, dataGenerator.msPerHour, 75, 0.0, 'color',
                        );
                        colorSeries.modelMapper.model.appendNamedRowData(colorData);
                        let lastTimeAxisWidth = timeAxis.width;
                        timeAxis.widthChanged.connect(() => {
                            if (lastTimeAxisWidth > 0)
                                return;
                            lastTimeAxisWidth = timeAxis.width;
                            if (valueAxis.scaleMode == ValueAxis.Normal
                                || valueAxis.scaleMode == ValueAxis.Logarithmic
                            ) {
                                const minValue = valueAxis.minValue;
                                const minLogical = colorSeries.valueToLogical(minValue);;
                                valueAxis.setVisibleLogicalRange(minLogical, 0);
                                valueAxis.zoom(0.5, 0);
                                valueAxis.contentY += 85
                                //valueAxis.pan(85);
                            } else if (valueAxis.scaleMode == ValueAxis.Percentage) {
                                valueAxis.setVisibleLogicalRange(0, 200);
                            } else if (valueAxis.scaleMode == ValueAxis.IndexedTo100) {
                                valueAxis.setVisibleLogicalRange(-100, 100);
                            }
                        });
                    }
                    Item {
                        id: pane
                        objectName: 'pane'
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        GridLines {
                            anchors.fill: parent
                            axes: [timeAxis, valueAxis]
                        }
                        ColorSeries {
                            id: colorSeries
                            anchors.fill: parent
                            timeAxis: timeAxis
                            valueAxis: valueAxis
                            histogramAppearance {
                                baseValue: 0
                                barWidth: 0.92
                            }
                        }
                        PaneLabel {
                            property bool even: parent.parent.parent.index % 2
                            x: even ? 5 : parent.width - width - 5
                            text: {
                                switch (pane.parent.parent.modelData) {
                                    case ValueAxis.Normal:
                                        return 'Normal';
                                    case ValueAxis.Logarithmic:
                                        return 'Logarithmic';
                                    case ValueAxis.Percentage:
                                        return 'Percentage';
                                    case ValueAxis.IndexedTo100:
                                        return 'IndexedTo100';
                                    default:
                                        return 'Default';
                                }
                            }
                            font.pixelSize: 12
                            cornerRadius: 0
                        }
                        CrosshairsHandler{
                            verticalCrosshair: verticalCrosshair
                            horizontalCrosshair: horizontalCrosshair
                            valueAxis: valueAxis
                            timeAxis: timeAxis
                        }
                    }
                    ValueAxis {
                        id: valueAxis
                        objectName: 'valueAxis'
                        scaleMode: parent.parent.modelData
                        ticksAlignment: parent.parent.index % 2 ? Qt.AlignRight : Qt.AlignLeft
                        Layout.fillHeight: true
                        ValueBoundary on contentY {
                            valueAxis: valueAxis
                        }
                    }
                    TimeAxis {
                        id: timeAxis
                        objectName: 'timeAxis'
                        ticksAlignment: Qt.AlignTop
                        Layout.fillWidth: true
                        barSpacing: 6
                        rightOffset: 2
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
        }
    }
}
