// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

import QtQuick
import QtQuick.Controls.FluentWinUI3
import QtQuick.Layouts
import QtGraphs
import CustomSeriesCanvasExample

ApplicationWindow {
    id: mainWindow
    width: 1280
    height: 760
    minimumWidth: 800
    minimumHeight: 500
    visible: true
    title: qsTr("Wealth and health of nations")

    // All colors derive from the palette, so the window follows the platform's
    // light or dark color scheme.
    readonly property color textColor: palette.windowText
    readonly property color mutedTextColor: Qt.alpha(palette.windowText, 0.65)
    readonly property color lineColor: Qt.alpha(palette.windowText, 0.12)

    color: palette.window

    ColumnLayout {
        id: mainView
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        ColumnLayout {
            spacing: 4

            Label {
                text: qsTr("Wealth and health of nations")
                font.pixelSize: 26
                font.weight: Font.DemiBold
            }
            Label {
                text: qsTr("Life expectancy against GDP per capita, 2015–2020. Bubble area shows population.")
                color: mainWindow.mutedTextColor
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 12
            color: mainWindow.palette.base
            border.color: mainWindow.lineColor

            GraphsView {
                id: graphsView
                anchors.fill: parent
                anchors.margins: 12
                useCanvasPainter: true

                theme: GraphsTheme {
                    backgroundVisible: false
                    plotAreaBackgroundVisible: false
                    labelTextColor: mainWindow.mutedTextColor
                    grid.mainColor: mainWindow.lineColor
                    grid.subColor: mainWindow.lineColor
                    axisX.mainColor: mainWindow.lineColor
                    axisY.mainColor: mainWindow.lineColor
                }

                //! [axes]
                // Axis ranges follow the data, rounded outwards to whole tick steps
                // with a margin so edge bubbles aren't clipped.
                axisX: ValueAxis {
                    readonly property real step: 10000
                    readonly property real margin: (bubbleSeries.maxX - bubbleSeries.minX) * 0.1
                    min: Math.floor((bubbleSeries.minX - margin) / step) * step
                    max: Math.ceil((bubbleSeries.maxX + margin) / step) * step
                    tickInterval: step
                    subTickCount: 0
                    labelDecimals: 0
                    labelFormat: "$%.0f"
                    titleText: qsTr("GDP per capita (current US$)")
                    titleColor: mainWindow.mutedTextColor
                    titleVisible: true
                }
                axisY: ValueAxis {
                    readonly property real step: 2
                    readonly property real margin: (bubbleSeries.maxY - bubbleSeries.minY) * 0.1
                    min: Math.floor((bubbleSeries.minY - margin) / step) * step
                    max: Math.ceil((bubbleSeries.maxY + margin) / step) * step
                    tickInterval: step
                    subTickCount: 0
                    labelDecimals: 0
                    titleText: qsTr("Life expectancy at birth (years)")
                    titleColor: mainWindow.mutedTextColor
                    titleVisible: true
                }
                //! [axes]

                //! [series]
                BubbleSeries {
                    id: bubbleSeries
                    Component.onCompleted: {
                        if (!bubbleSeries.loadCsv("qrc:/data/bubble_data_subset.csv"))
                            console.warn("Failed to load bubble data");
                    }
                }
                //! [series]
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 40

            YearRangeSelector {
                Layout.preferredWidth: 280
                Layout.alignment: Qt.AlignTop
                series: bubbleSeries
            }

            CountryLegend {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                series: bubbleSeries
            }
        }
    }
}
