// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtTimeSeriesCharts

Item {
    anchors.fill: parent
    property var verticalCrosshair: null
    property var horizontalCrosshair: null
    property var timeAxis: null
    property var valueAxis: null
    property var secondaryValueAxis: null
    property var parentToAssign: null
    property point position: Qt.point(0, 0);
    property int timeIndex: -1;
    property bool hovered: false;

    HoverHandler {
        target: parent
        onHoveredChanged: {
            parent.hovered = hovered;
            verticalCrosshair.opacity = +hovered;
            horizontalCrosshair.opacity = +hovered;
            if (hovered) {
                if (parentToAssign) {
                    verticalCrosshair.parent = parentToAssign;
                    horizontalCrosshair.parent = parentToAssign;
                }
                verticalCrosshair.timeAxis = timeAxis;
                verticalCrosshair.valueAxis = valueAxis;
                horizontalCrosshair.timeAxis = timeAxis;
                horizontalCrosshair.valueAxis = valueAxis;
                horizontalCrosshair.secondaryValueAxis = secondaryValueAxis;
            }
        }

        function valueAxisText(valueAxis, position) {
            const posValue = parent.mapToItem(valueAxis, position);
            if (posValue.y < 0 || posValue.y > valueAxis.height)
                return '';
            const logical = valueAxis.coordinateToLogical(posValue.y);
            if (!isFinite(logical))
                return '';
            return valueAxis.logicalToLabel(logical);
        }

        function handlePointChanged() {
            const pos = parent.mapToItem(horizontalCrosshair.parent, point.position);

            const horzText = valueAxisText(valueAxis, point.position);
            horizontalCrosshair.text = horzText;
            if (secondaryValueAxis) {
                const secondaryText = valueAxisText(secondaryValueAxis, point.position);
                horizontalCrosshair.secondaryText = secondaryText;
            }
            horizontalCrosshair.y = pos.y - horizontalCrosshair.height * 0.5;
            horizontalCrosshair.opacity = 1;

            const posTime = parent.mapToItem(timeAxis, point.position);
            const logical = timeAxis.coordinateToLogical(posTime.x);
            if (!isFinite(logical)) {
                verticalCrosshair.opacity = 0;
                return;
            }
            const index = Math.round(logical);
            timeIndex = index;
            const timeX = timeAxis.logicalToCoordinate(index);
            const x = timeAxis.mapToItem(
                verticalCrosshair.parent,
                Qt.point(timeX, 0),
            ).x;
            parent.position = Qt.point(x, pos.y);
            verticalCrosshair.text = timeAxis.logicalToLabel(index);
            verticalCrosshair.x = x - verticalCrosshair.width * 0.5;
            verticalCrosshair.opacity = 1;
        }

        onPointChanged: () => handlePointChanged()
    }

    MouseArea {
        anchors.fill: parent
        propagateComposedEvents: true
        onPressed: event => {
            verticalCrosshair.opacity = 0;
            horizontalCrosshair.opacity = 0;
            event.accepted = false;
        }
    }

}
