import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Dialogs

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: window
    visible: true
    width: 1300
    height: 820
    title: "JSON Studio"
    color: "#1b1b1b"

    property string selectedJson: ""

    // ---------------- FILE DIALOG ----------------
    FileDialog {
        id: fileDialog
        title: "Open JSON file"
        nameFilters: ["JSON files (*.json)", "All files (*)"]

        onAccepted: {
            jsonHandler.loadJson(selectedFile)
        }
    }

    // ---------------- MENU BAR ----------------
    menuBar: MenuBar {
        Menu {
            title: "File"

            MenuItem {
                text: "Open JSON"
                onTriggered: fileDialog.open()
            }

            MenuSeparator {}

            MenuItem {
                text: "Exit"
                onTriggered: Qt.quit()
            }
        }
    }

    // ---------------- MAIN LAYOUT ----------------
    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ================= SEARCH BAR =================
        Rectangle {
            Layout.fillWidth: true
            height: 46
            color: "#202225"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                Text {
                    text: "🔎"
                    color: "#9aa0a6"
                    font.pixelSize: 14
                }

                TextField {
                    Layout.fillWidth: true
                    placeholderText: "Search JSON structure..."
                    color: "white"

                    background: Rectangle {
                        color: "#2b2d31"
                        radius: 6
                        border.color: "#3a3d44"
                    }

                    onAccepted: jsonHandler.find(text)
                }
            }
        }

        // ================= CONTENT =================
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // ---------------- LEFT PANEL ----------------
            Rectangle {
                Layout.preferredWidth: 380
                Layout.fillHeight: true
                color: "#1f1f1f"
                border.color: "#2a2a2a"

                ListView {
                    id: myListView
                    anchors.fill: parent
                    anchors.margins: 6

                    model: jsonModel
                    reuseItems: true
                    cacheBuffer: 120
                    clip: true

                    delegate: Rectangle {
                        width: myListView.width
                        height: 40
                        radius: 6

                        property bool hovered: false
                        property bool active: false

                        color: active ? "#3a3f4b"
                                     : hovered ? "#2a2d35"
                                     : "transparent"

                        border.color: active ? "#5a6cff" : "transparent"

                        Text {
                            text: name
                            color: "#e6e6e6"
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            font.pixelSize: 13
                            elide: Text.ElideRight
                        }

                        MouseArea {
                            anchors.fill: parent
                            hoverEnabled: true

                            onEntered: hovered = true
                            onExited: hovered = false

                            onClicked: {
                                myListView.currentIndex = index
                                jsonHandler.loadSelectedJson(name)
                            }
                        }
                    }

                    ScrollBar.vertical: ScrollBar {
                        policy: ScrollBar.AsNeeded
                    }

                    // infinite scroll
                    onContentYChanged: {
                        if (!jsonHandler.loading &&
                            jsonHandler.hasMoreData &&
                            contentY + height >= contentHeight - 80) {
                            jsonHandler.loadNextChunk()
                        }
                    }
                }
            }

            // ---------------- RIGHT PANEL ----------------
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#151515"

                TextArea {
                    anchors.fill: parent
                    anchors.margins: 10

                    text: selectedJson
                    readOnly: true
                    wrapMode: Text.NoWrap

                    font.family: "JetBrains Mono"
                    font.pixelSize: 12
                    color: "#dcdcdc"

                    background: Rectangle {
                        color: "transparent"
                    }
                }
            }
        }

        // ---------------- LOADING BAR ----------------
        Rectangle {
            Layout.fillWidth: true
            height: jsonHandler.loading ? 34 : 0
            visible: jsonHandler.loading
            color: "#202225"

            Row {
                anchors.centerIn: parent
                spacing: 8

                BusyIndicator {
                    running: true
                    width: 18
                    height: 18
                }

                Text {
                    text: "Loading data..."
                    color: "#aaa"
                    font.pixelSize: 12
                }
            }
        }

        // ---------------- FOOTER ----------------
        Text {
            Layout.alignment: Qt.AlignHCenter
            text: "End of dataset"
            color: "#666"
            visible: !jsonHandler.hasMoreData && jsonModel.count > 0
            font.pixelSize: 11
            padding: 6
        }
    }
}
