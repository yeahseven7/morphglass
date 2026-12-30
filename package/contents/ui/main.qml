/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/

import QtQuick
import org.kde.kwin

SceneEffect {
    id: effect

    delegate: Rectangle {
        color: "#dd151922"
        radius: 18
        border.width: 1
        border.color: "#55ffffff"

        Column {
            anchors.centerIn: parent
            spacing: 12

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "MorphGlass"
                color: "white"
                font.pixelSize: 30
                font.weight: Font.DemiBold
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Spatial desktop prototype"
                color: "#c8d0dc"
                font.pixelSize: 14
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Press Meta+Ctrl+M or click to dismiss"
                color: "#aab4c2"
                font.pixelSize: 12
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: effect.visible = false
        }
    }

    ShortcutHandler {
        name: "MorphGlass Toggle"
        text: "Toggle MorphGlass prototype"
        sequence: "Meta+Ctrl+M"
        onActivated: effect.visible = !effect.visible
    }
}
