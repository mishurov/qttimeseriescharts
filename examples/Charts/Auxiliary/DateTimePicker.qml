// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

Item {
    property date dateTime: new Date(undefined)
    property var onEditingFinished: () => {}
    width: layout.width
    height: layout.height
    FontMetrics {
        id: fontMetrics
    }
    RowLayout {
        id: layout
        TextField {
            Layout.preferredWidth: fontMetrics.advanceWidth(placeholderText) + 27
            rightPadding: 1
            placeholderText: 'hh:mm:ss'
            //inputMask: '99:99:99;_'
            inputMethodHints: Qt.ImhTime
            text: (
                !isNaN(parent.parent.dateTime)
                ? (
                     String(parent.parent.dateTime.getHours()).padStart(2, '0')
                     + ':'
                     + String(parent.parent.dateTime.getMinutes()).padStart(2, '0')
                     + ':'
                     + String(parent.parent.dateTime.getSeconds()).padStart(2, '0')
                )
                : ''
            )
            validator: RegularExpressionValidator {
                regularExpression: /^([0-1]?[0-9]?|2[0-3]):([0-5]?[0-9]?):([0-5][0-9]?)$/
            }
            property var strictRe: /^([0-1][0-9]|2[0-3]):([0-5][0-9]):([0-5][0-9])$/

            onEditingFinished: {
                if (!strictRe.test(text))
                    return;
                const [hours, minutes, seconds] = text.split(':').map(Number);
                let dateTime = parent.parent.dateTime;
                if (isNaN(dateTime)) {
                    dateTime = new Date();
                }
                dateTime.setHours(hours, minutes, seconds);
                //const offset = dateTime.getTimezoneOffset();
                //dateTime.setMinutes(dateTime.getMinutes() + offset);
                if (dateTime.getTime() == parent.parent.dateTime.getTime())
                    return;
                parent.parent.dateTime = dateTime;
                parent.parent.onEditingFinished();
            }
        }

        TextField {
            Layout.preferredWidth: fontMetrics.advanceWidth(placeholderText) + 30
            rightPadding: 1
            placeholderText: 'DD.MM.YYYY'
            //inputMask: '99.99.9999;_'
            inputMethodHints: Qt.ImhDate
            text: (
                !isNaN(parent.parent.dateTime)
                ? (
                     String(parent.parent.dateTime.getDate()).padStart(2, '0')
                     + '.'
                     + String(parent.parent.dateTime.getMonth() + 1).padStart(2, '0')
                     + '.'
                     + String(parent.parent.dateTime.getFullYear()).padStart(2, '0')
                )
                : ''
            )
            validator: RegularExpressionValidator {
                regularExpression: /^(0[1-9]?|[12]?[0-9]?|3[01]?)\.(0?[1-9]?|1?[012]?)\.?(19|20)?\d?\d?$/
            }
            property var strictRe: /^(0[1-9]|[12][0-9]|3[01])\.(0[1-9]|1[012])\.(19|20)\d\d$/

            onEditingFinished: {
                if (!strictRe.test(text))
                    return;
                const [day, month, year] = text.split('.').map(Number);
                let dateTime = parent.parent.dateTime;
                if (isNaN(dateTime)) {
                    dateTime = new Date();
                }
                dateTime.setDate(day);
                dateTime.setMonth(month - 1);
                dateTime.setYear(year);
                //const offset = dateTime.getTimezoneOffset();
                //dateTime.setMinutes(dateTime.getMinutes() + offset);
                if (dateTime.getTime() == parent.parent.dateTime.getTime())
                    return;
                parent.parent.dateTime = dateTime;
                parent.parent.onEditingFinished();
            }
        }
    }
    Material.theme: Material.Dark
    Material.accent: Material.BlueGrey
}
