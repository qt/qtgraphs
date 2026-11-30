// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only

// Regression test for QTBUG-150641: axis titles must be placed entirely outside the axis
// labels, with a gap that doesn't depend on the title font size.

import QtQuick
import QtGraphs
import QtTest

Item {
    id: top
    width: 800
    height: 600

    // Tolerance in pixels for rounding and for the glyph hinting of the measured ink.
    readonly property real tol: 1.0

    TextMetrics {
        id: metrics
    }

    Component {
        id: singleComp
        GraphsView {
            property alias xAxis: xa
            property alias yAxis: ya
            anchors.fill: parent
            dynamicLabelMargins: true
            axisX: ValueAxis {
                id: xa
                max: 10
                titleText: "Bottom title"
                titleFont.pixelSize: 40
            }
            axisY: ValueAxis {
                id: ya
                max: 10
                titleText: "Left title"
                titleFont.pixelSize: 40
            }
        }
    }

    Component {
        id: multiComp
        GraphsView {
            property alias leftA: ya
            property alias leftB: yb
            property alias rightC: yc
            anchors.fill: parent
            dynamicLabelMargins: true
            axisX: ValueAxis {
                max: 10
                titleText: "Bottom title"
                titleFont.pixelSize: 40
            }
            axisY: ValueAxis {
                id: ya
                max: 10
                titleText: "Left A"
                titleFont.pixelSize: 40
            }
            LineSeries {
                axisY: ValueAxis {
                    id: yb
                    alignment: Qt.AlignLeft
                    max: 1000
                    titleText: "Left B"
                    titleFont.pixelSize: 40
                }
            }
            LineSeries {
                axisY: ValueAxis {
                    id: yc
                    alignment: Qt.AlignRight
                    max: 50
                    titleText: "Right C"
                    titleFont.pixelSize: 40
                }
            }
        }
    }

    Component {
        id: fontComp
        GraphsView {
            property alias yAxis: ya
            anchors.fill: parent
            dynamicLabelMargins: true
            axisX: ValueAxis {}
            axisY: ValueAxis {
                id: ya
                max: 10
                titleText: "Left title"
            }
        }
    }

    Component {
        id: panComp
        GraphsView {
            property alias yAxis: ya
            property alias yAxis2: yb
            anchors.fill: parent
            dynamicLabelMargins: true
            axisX: ValueAxis {
                titleText: "Bottom title"
                titleFont.pixelSize: 40
            }
            axisY: ValueAxis {
                id: ya
                min: 0
                max: 8
                pan: -6
                labelDecimals: 2
                titleText: "Left A"
                titleFont.pixelSize: 40
            }
            LineSeries {
                axisY: ValueAxis {
                    id: yb
                    alignment: Qt.AlignLeft
                    min: 0
                    max: 8
                    pan: -6
                    labelDecimals: 2
                    titleText: "Left B"
                    titleFont.pixelSize: 40
                }
            }
        }
    }

    TestCase {
        id: tc
        name: "AxisTitles"
        when: windowShown

    // Collects all Text items below item
    function collectTexts(item, out) {
        for (var i = 0; i < item.children.length; ++i) {
            var c = item.children[i]
            if (c.hasOwnProperty("text") && c.hasOwnProperty("contentWidth"))
                out.push(c)
            collectTexts(c, out)
        }
        return out
    }

    function findTitle(view, str) {
        var all = collectTexts(view, [])
        for (var i = 0; i < all.length; ++i) {
            if (all[i].text === str && all[i].visible)
                return all[i]
        }
        return null
    }

    // Visible, non-empty text items that are not one of the given titles
    function labelRects(view, titleStrings) {
        var all = collectTexts(view, [])
        var rects = []
        for (var i = 0; i < all.length; ++i) {
            var t = all[i]
            if (!t.visible || t.text === "" || titleStrings.indexOf(t.text) >= 0)
                continue
            rects.push(view.mapFromItem(t, 0, 0, t.width, t.height)) // rotation aware
        }
        return rects
    }

    // The title's ink in the view's coordinates. Titles are placed by their ink, not by
    // their item box, which includes the font's leading and descent.
    function titleInk(view, title) {
        metrics.font = title.font
        metrics.text = title.text
        var tight = metrics.tightBoundingRect
        var y = title.baselineOffset + tight.y
        return view.mapFromItem(title, 0, y, title.width, tight.height)
    }

    function overlaps(a, b) {
        return a.x < b.x + b.width && b.x < a.x + a.width
            && a.y < b.y + b.height && b.y < a.y + a.height
    }

    // Smallest distance between two rects, 0 if they intersect
    function distance(a, b) {
        var dx = Math.max(0, Math.max(a.x - (b.x + b.width), b.x - (a.x + a.width)))
        var dy = Math.max(0, Math.max(a.y - (b.y + b.height), b.y - (a.y + a.height)))
        return Math.sqrt(dx * dx + dy * dy)
    }

    function expectClearOfLabels(view, titles, titleStrings, msg) {
        var labels = labelRects(view, titleStrings)
        verify(labels.length > 0, msg + ": no labels found")
        for (var i = 0; i < titles.length; ++i) {
            var ink = titleInk(view, titles[i])
            for (var j = 0; j < labels.length; ++j) {
                verify(!overlaps(ink, labels[j]),
                       msg + ": title '" + titles[i].text + "' ink " + JSON.stringify(ink)
                       + " overlaps label " + JSON.stringify(labels[j]))
            }
        }
    }

    // Wait until layout produced the titles and some labels
    function setup(tc, comp, titleStrings) {
        var view = tc.createTemporaryObject(comp, top)
        verify(view)
        tryVerify(function() {
            for (var i = 0; i < titleStrings.length; ++i) {
                var t = findTitle(view, titleStrings[i])
                if (!t || t.width <= 0)
                    return false
            }
            return labelRects(view, titleStrings).length > 0
        })
        waitForRendering(view)
        return view
    }

        function test_singleChartTitlesOutsideLabels() {
            var strs = ["Bottom title", "Left title"]
            var view = setup(tc, singleComp, strs)
            var titles = [findTitle(view, strs[0]), findTitle(view, strs[1])]
            expectClearOfLabels(view, titles, strs, "single")

            // Bottom title must be below the labels, left title left of them
            var labels = labelRects(view, strs)
            var bottomInk = titleInk(view, titles[0])
            var leftInk = titleInk(view, titles[1])
            var lowestLabelBottom = 0
            var leftmostLabel = 1e9
            for (var i = 0; i < labels.length; ++i) {
                // only labels sharing the title's span belong to that axis' band
                if (labels[i].y > view.height / 2)
                    lowestLabelBottom = Math.max(lowestLabelBottom, labels[i].y + labels[i].height)
                if (labels[i].x < view.width / 2)
                    leftmostLabel = Math.min(leftmostLabel, labels[i].x)
            }
            verify(bottomInk.y >= lowestLabelBottom + 8 - top.tol,
                   "bottom gap " + (bottomInk.y - lowestLabelBottom))
            verify(leftInk.x + leftInk.width <= leftmostLabel - 8 + top.tol,
                   "left gap " + (leftmostLabel - (leftInk.x + leftInk.width)))
        }

        function test_multipleAxesSameOrientation() {
            var strs = ["Bottom title", "Left A", "Left B", "Right C"]
            var view = setup(tc, multiComp, strs)
            var titles = []
            for (var i = 0; i < strs.length; ++i)
                titles.push(findTitle(view, strs[i]))
            // No title ink intersects any label of any axis...
            expectClearOfLabels(view, titles, strs, "multi")
            // ...and keeps a margin to every label
            var labels = labelRects(view, strs)
            for (i = 0; i < titles.length; ++i) {
                var ink = titleInk(view, titles[i])
                for (var j = 0; j < labels.length; ++j) {
                    verify(distance(ink, labels[j]) >= top.tol,
                           "title '" + strs[i] + "' touches label " + JSON.stringify(labels[j]))
                }
            }
            // Titles don't intersect each other
            for (i = 0; i < titles.length; ++i)
                for (j = i + 1; j < titles.length; ++j)
                    verify(!overlaps(titleInk(view, titles[i]), titleInk(view, titles[j])),
                           strs[i] + " overlaps " + strs[j])
        }

        // The gap between labels and title must not depend on the title font size
        function leftTitleGap(pixelSize) {
            var strs = ["Left title"]
            var view = setup(tc, fontComp, strs)
            view.yAxis.titleFont.pixelSize = pixelSize
            waitForRendering(view)
            tryVerify(function() { return findTitle(view, strs[0]) !== null })
            var ink = titleInk(view, findTitle(view, strs[0]))
            var labels = labelRects(view, strs)
            var leftmost = 1e9
            for (var i = 0; i < labels.length; ++i) {
                if (labels[i].x < view.width / 2)
                    leftmost = Math.min(leftmost, labels[i].x)
            }
            return leftmost - (ink.x + ink.width)
        }

        function test_gapIndependentOfFontSize() {
            var small = leftTitleGap(12)
            var large = leftTitleGap(40)
            verify(Math.abs(small - large) <= 2,
                   "gap 12px=" + small + " 40px=" + large)
            verify(small >= 8 - top.tol, "small gap " + small)
            verify(large >= 8 - top.tol, "large gap " + large)
        }

        function test_pannedNegativeLabels() {
            var strs = ["Bottom title", "Left A", "Left B"]
            var view = setup(tc, panComp, strs)
            var titles = []
            for (var i = 0; i < strs.length; ++i)
                titles.push(findTitle(view, strs[i]))
            expectClearOfLabels(view, titles, strs, "panned")

            // Labels of the two left axes must not overlap each other
            var labels = labelRects(view, strs)
            var neg = 0
            for (i = 0; i < labels.length; ++i) {
                for (var j = i + 1; j < labels.length; ++j)
                    verify(!overlaps(labels[i], labels[j]),
                           "labels overlap " + JSON.stringify(labels[i])
                           + " " + JSON.stringify(labels[j]))
            }
            // Actual text of the labels must fit its box: contentWidth <= width
            var all = collectTexts(view, [])
            for (i = 0; i < all.length; ++i) {
                if (all[i].visible && all[i].text.indexOf("-") === 0) {
                    ++neg
                    verify(all[i].contentWidth <= all[i].width + top.tol,
                           "label '" + all[i].text + "' wider than its box")
                }
            }
            verify(neg > 0, "no negative labels shown")
        }
    }
}
