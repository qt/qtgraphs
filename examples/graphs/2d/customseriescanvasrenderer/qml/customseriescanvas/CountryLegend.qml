// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.FluentWinUI3
import QtQuick.Layouts
import CustomSeriesCanvasExample

// Legend listing every country in the series with its assigned color.
// Clicking an entry shows or hides that country's bubbles.
ColumnLayout {
    id: root

    required property BubbleSeries series

    spacing: 8

    RowLayout {
        Layout.fillWidth: true

        Label {
            text: qsTr("Countries")
            font.pixelSize: 12
            font.weight: Font.DemiBold
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 0.8
            opacity: 0.65
        }

        Item {
            Layout.fillWidth: true
        }

        Button {
            text: qsTr("Show all")
            flat: true
            onClicked: root.series.visibleCountries = root.series.countries
        }

        Button {
            text: qsTr("Hide all")
            flat: true
            onClicked: root.series.visibleCountries = []
        }
    }

    Flow {
        Layout.fillWidth: true
        spacing: 8

        Repeater {
            model: root.series.countries

            delegate: LegendItem {
                required property string modelData

                country: modelData
                swatchColor: root.series.getColor(modelData)
                checked: root.series.visibleCountries.includes(modelData)
                onToggled: root.series.setCountryVisible(modelData, !checked)
            }
        }
    }
}
