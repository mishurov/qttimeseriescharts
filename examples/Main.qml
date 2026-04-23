// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material
import './Tabs'

ApplicationWindow {
    id: app
    width: 900
    //width: 650
    height: 500
    visible: true
    title: qsTr("Qt Time Series Charts")

    //Material.theme: Material.Light
    Material.theme: Material.Dark
    Material.accent: Material.BlueGrey

    TabBar {
        id: bar
        z: 1
        width: parent.width
        TabButton {
            text: qsTr("Overview")
        }
        TabButton {
            text: qsTr("Layouts")
        }
        TabButton {
            text: qsTr("Rendering")
        }
        TabButton {
            text: qsTr("Fluidity")
        }
        TabButton {
            text: qsTr("Data")
        }
    }

    StackLayout {
        width: parent.width
        anchors.top: bar.bottom
        anchors.bottom: parent.bottom
        currentIndex: bar.currentIndex
        ScrollView {
            ScrollBar.vertical: FluentScrollBar {}
            contentWidth: width
            contentHeight: overview.height
            Overview { id: overview }
        }
        ScrollView {
            ScrollBar.vertical: FluentScrollBar {}
            contentWidth: width
            contentHeight: layouts.height
            Layouts { id: layouts }
        }
        ScrollView {
            ScrollBar.vertical: FluentScrollBar {}
            contentWidth: width
            contentHeight: rendering.height
            Rendering { id: rendering }
        }
        ScrollView {
            ScrollBar.vertical: FluentScrollBar {}
            contentWidth: width
            contentHeight: fluidity.height
            Fluidity { id: fluidity }
        }
        ScrollView {
            ScrollBar.vertical: FluentScrollBar {}
            contentWidth: width
            contentHeight: data.height
            Data { id: data }
        }
    }
}
