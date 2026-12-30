/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
import QtQuick

Item {
    id: root

    property var windows: []
    property int selectedIndex: 0

    Rectangle {
        anchors.fill: parent
        color: "#b90b1019"
    }

    Rectangle {
        anchors.fill: parent
        anchors.margins: 20
        radius: 28
        color: "#ee171d29"
        border.width: 1
        border.color: "#38ffffff"

        Column {
            anchors.fill: parent
            anchors.margins: 30
            spacing: 22

            Row {
                width: parent.width
                spacing: 12

                Column {
                    spacing: 4
                    Text {
                        text: "Your windows"
                        color: "#f4f6fb"
                        font.pixelSize: 28
                        font.weight: Font.DemiBold
                    }
                    Text {
                        text: root.windows.length === 1
                              ? "1 open window"
                              : root.windows.length + " open windows"
                        color: "#aeb9c9"
                        font.pixelSize: 13
                    }
                }

                Item { width: 1; height: 1 }
            }

            GridView {
                id: windowGrid
                width: parent.width
                height: parent.height - 94
                cellWidth: Math.max(220, Math.floor(width / 3))
                cellHeight: 164
                clip: true
                model: root.windows
                currentIndex: root.selectedIndex
                interactive: contentHeight > height

                delegate: Rectangle {
                    required property int index
                    required property var modelData

                    width: windowGrid.cellWidth - 14
                    height: windowGrid.cellHeight - 14
                    radius: 18
                    color: index === root.selectedIndex ? "#354d70" : "#202938"
                    border.width: index === root.selectedIndex ? 2 : 1
                    border.color: index === root.selectedIndex ? "#9cc8ff" : "#35ffffff"

                    Column {
                        anchors.fill: parent
                        anchors.margins: 17
                        spacing: 10

                        Rectangle {
                            width: parent.width
                            height: 64
                            radius: 10
                            color: "#111925"
                            border.width: 1
                            border.color: "#20ffffff"

                            Text {
                                anchors.centerIn: parent
                                text: modelData.application.length > 0
                                      ? modelData.application.substring(0, 1).toUpperCase()
                                      : "W"
                                color: "#d5e6ff"
                                font.pixelSize: 30
                                font.weight: Font.DemiBold
                            }
                        }

                        Text {
                            width: parent.width
                            text: modelData.title
                            color: "#f4f6fb"
                            font.pixelSize: 14
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                            maximumLineCount: 1
                        }

                        Text {
                            width: parent.width
                            text: modelData.application + (modelData.minimized ? " · Minimized" : "")
                            color: "#aeb9c9"
                            font.pixelSize: 11
                            elide: Text.ElideRight
                        }
                    }
                }
            }

            Text {
                text: "Arrow keys to navigate     Enter to activate     Esc to close"
                color: "#9eabba"
                font.pixelSize: 12
            }
        }
    }

    Text {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 38
        anchors.bottomMargin: 32
        text: "MORPHGLASS"
        color: "#64748b"
        font.pixelSize: 10
        font.letterSpacing: 2
    }
}
