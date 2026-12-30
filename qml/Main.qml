/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
import QtQuick

Item {
    Rectangle {
        anchors.fill: parent
        radius: 22
        color: "#e91a202c"
        border.width: 1
        border.color: "#45ffffff"
        Column {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 9
            Text {
                text: "MorphGlass"
                color: "#f5f7fb"
                font.pixelSize: 27
                font.weight: Font.DemiBold
            }
            Text {
                text: "Spatial desktop, not another tiling manager."
                color: "#d1d8e4"
                font.pixelSize: 14
            }
            Rectangle { width: 42; height: 3; radius: 2; color: "#8dbdff" }
            Text {
                text: "Native KWin effect  •  Meta + Ctrl + M to close"
                color: "#aeb9c9"
                font.pixelSize: 12
            }
        }
    }
}
