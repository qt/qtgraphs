// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

import QtQuick
import QtQuick.Controls.FluentWinUI3

// A single legend entry shown as a pill: a color dot next to a label. Tapping
// the pill toggles it. Hidden entries lose their tint and are dimmed.
Rectangle {
    id: root

    required property string country
    required property color swatchColor
    property bool checked: true

    signal toggled()

    implicitWidth: row.implicitWidth + 24
    implicitHeight: row.implicitHeight + 12
    radius: height / 2

    color: {
        if (root.checked)
            return Qt.alpha(root.swatchColor, hover.hovered ? 0.24 : 0.16);
        return hover.hovered ? Qt.alpha(root.palette.windowText, 0.06) : "transparent";
    }
    border.color: root.checked ? Qt.alpha(root.swatchColor, 0.6)
                               : Qt.alpha(root.palette.windowText, 0.2)

    Behavior on color {
        ColorAnimation { duration: 120 }
    }

    Accessible.role: Accessible.CheckBox
    Accessible.name: root.country
    Accessible.checkable: true
    Accessible.checked: root.checked
    Accessible.onToggleAction: root.toggled()

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 8

        Rectangle {
            anchors.verticalCenter: parent.verticalCenter
            width: 10
            height: 10
            radius: width / 2
            color: root.swatchColor
            opacity: root.checked ? 1.0 : 0.35
        }

        Label {
            anchors.verticalCenter: parent.verticalCenter
            text: root.country
            opacity: root.checked ? 1.0 : 0.55
        }
    }

    HoverHandler {
        id: hover
        cursorShape: Qt.PointingHandCursor
    }

    TapHandler {
        onTapped: root.toggled()
    }
}
