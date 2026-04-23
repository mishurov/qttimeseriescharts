// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts

Text {
    text: qsTr("Heading text")
    font.pixelSize: 15
    color: '#888'
    Layout.preferredWidth: parent.width - parent.padding * 2
    Layout.topMargin: parent.padding
    Layout.leftMargin: parent.padding
    Layout.rightMargin: parent.padding
    Layout.bottomMargin: parent.padding * 0.35
}
