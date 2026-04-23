// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Controls

Label {
    text: 'Label'
    font.pixelSize: 12
    lineHeight: 1.4
    color: 'white'
    property real cornerRadius: 4
    background: Rectangle {
        color: '#bb555555'
        radius: parent.cornerRadius
    }
    x: 10
    y: 10
    leftInset: -5
    rightInset: -5
    topInset: -2
    bottomInset: 2
}
