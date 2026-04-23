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

    Component.onCompleted: {
        const now = new Date();
        now.setSeconds(0, 0);
        const { candleData } = dataGenerator.generateCandlesBackward(
            now, dataGenerator.msPerHour, 75, 120.0, 'ukzbs',
        );
        leftOhlcSeries.modelMapper.model.appendNamedRowData(candleData);
        rightOhlcSeries.modelMapper.model.appendNamedRowData(candleData);

        let lastTimeAxisWidth = leftTimeAxis.width;
        leftTimeAxis.widthChanged.connect(() => {
            if (lastTimeAxisWidth > 0)
                return;
            lastTimeAxisWidth = leftTimeAxis.width;
            rightValueAxis.autoScale.scale(false);
            leftValueAxis.autoScale.scale(false);
        });
    }

    RowLayout {
        anchors.fill: parent
        spacing: 5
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

                    DragHandler {
                        id: drag
                        snapMode: DragHandler.NoSnap
                        target: null
                        property bool panEnabled: true

                        function returnToBounds() {
                            if (leftTimeAxis.contentX < leftTimeAxis.width * 0.5 - leftTimeAxis.contentWidth)
                                leftTimeAxis.contentX = leftTimeAxis.width * 0.5 - leftTimeAxis.contentWidth;
                            else if (leftTimeAxis.contentX > leftTimeAxis.width * 0.5)
                                leftTimeAxis.contentX = leftTimeAxis.width * 0.5;
                            if (leftValueAxis.contentY < leftValueAxis.height * 0.5 - leftValueAxis.contentHeight)
                                leftValueAxis.contentY = leftValueAxis.height * 0.5 - leftValueAxis.contentHeight;
                            else if (leftValueAxis.contentY > leftValueAxis.height * 0.5)
                                leftValueAxis.contentY = leftValueAxis.height * 0.5;
                        }

                        onActiveChanged: {
                            panEnabled = false;
                            persistentTranslation.x = leftTimeAxis.contentX;
                            persistentTranslation.y = leftValueAxis.contentY;
                            panEnabled = true;
                            if (!active)
                                returnToBounds();
                        }
                        onActiveTranslationChanged: {
                            if (!panEnabled)
                                return;
                            leftTimeAxis.contentX = persistentTranslation.x;
                            leftValueAxis.contentY = persistentTranslation.y;
                        }
                    }
                    ZoomHandler {
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                        behaviorAnimations: [
                            animationContentX,
                            animationContentY,
                        ]
                    }

                    GridLines {
                        anchors.fill: parent
                        axes: [leftTimeAxis, leftValueAxis]
                    }
                    OhlcSeries {
                        id: leftOhlcSeries
                        anchors.fill: parent
                        timeAxis: leftTimeAxis
                        valueAxis: leftValueAxis
                    }
                }
                ValueAxis {
                    id: leftValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                    Behavior on contentY {
                        SpringAnimation {
                            id: animationContentY
                            spring: 2.5
                            damping: 0.15
                            epsilon: 0.25
                        }
                    }
                }
                TimeAxis {
                    id: leftTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    rightOffset: 2
                    Behavior on contentX {
                        SpringAnimation {
                            id: animationContentX
                            spring: 2.5
                            damping: 0.15
                            epsilon: 0.25
                        }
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

                    FlickablePane {
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                        flickableDirection: Flickable.HorizontalAndVerticalFlick
                    }
                    ZoomHandler {
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                    }
                    GridLines {
                        anchors.fill: parent
                        axes: [rightTimeAxis, rightValueAxis]
                    }
                    OhlcSeries {
                        id: rightOhlcSeries
                        anchors.fill: parent
                        timeAxis: rightTimeAxis
                        valueAxis: rightValueAxis
                    }
                }
                ValueAxis {
                    id: rightValueAxis
                    Layout.fillHeight: true
                    ticksAlignment: Qt.AlignLeft
                }
                TimeAxis {
                    id: rightTimeAxis
                    Layout.fillWidth: true
                    ticksAlignment: Qt.AlignTop
                    rightOffset: 2
                }
            }
        }
    }
}
