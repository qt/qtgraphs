// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

import QtQuick
import QtQuick.Controls.FluentWinUI3
import QtQuick.Layouts
import CustomSeriesCanvasExample

// Selects the range of years whose bubbles are shown.
ColumnLayout {
    id: root

    required property BubbleSeries series

    spacing: 8

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        Label {
            text: qsTr("Years")
            font.pixelSize: 12
            font.weight: Font.DemiBold
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 0.8
            opacity: 0.65
        }

        Item {
            Layout.fillWidth: true
        }

        Label {
            text: root.series.yearFrom === root.series.yearTo
                  ? root.series.yearFrom
                  : qsTr("%1 – %2").arg(root.series.yearFrom).arg(root.series.yearTo)
            font.weight: Font.DemiBold
        }
    }

    RangeSlider {
        id: slider

        Layout.fillWidth: true
        from: root.series.minYear
        to: root.series.maxYear
        stepSize: 1
        // snapMode: RangeSlider.SnapAlways

        first.value: root.series.yearFrom
        second.value: root.series.yearTo
        first.onMoved: root.series.yearFrom = Math.round(slider.first.value)
        second.onMoved: root.series.yearTo = Math.round(slider.second.value)
    }
}
