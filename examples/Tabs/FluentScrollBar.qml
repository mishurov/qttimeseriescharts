// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls.Basic

ScrollBar {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    orientation: Qt.Vertical
    width: 7
    policy: (parent.contentHeight > parent.height
        ? ScrollBar.AlwaysOn
        : ScrollBar.AlwaysOff)
    contentItem: Rectangle {
        implicitWidth: 7
        radius: implicitWidth / 2
        color: '#777'
        opacity: parent.active || parent.hovered ? 0.5 : 0.3
    }
}
