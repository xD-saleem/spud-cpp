import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Dialogs

ApplicationWindow {
    id: window
    visible: true
    width: 1300
    height: 820
    title: "JSON Studio"
    color: "#1b1b1b"

    property string selectedJson: ""

    Component.onCompleted: {
        console.log("Testing: Auto-loading JSON...")
        let testPath = "file:///home/slim/repos/saleem/cpp/Gigaroid/test.json"
        jsonHandler.loadJson(testPath)
    }

    // ================= Connections =================
    Connections {
        target: jsonHandler

        // Triggered if you want to inspect a slice's raw text on the right panel
        function onJsonLoaded(result) {
            selectedJson = result;
        }
    }

    // ---------------- FILE DIALOG ----------------
    FileDialog {
        id: fileDialog
        title: "Open JSON file"
        nameFilters: ["JSON files (*.json)", "All files (*)"]

        onAccepted: {
            console.log(selectedFile);
            jsonHandler.loadJson(selectedFile)
        }
    }

    // ---------------- MENU ----------------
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

            // ---------------- LEFT PANEL (LAZY VIEWPORT) ----------------
            Rectangle {
                id: viewport
                Layout.preferredWidth: 400
                Layout.fillHeight: true
                color: "#1f1f1f"
                border.color: "#2a2a2a"

                // Using ListView instead of Column+Repeater allows billions of rows 
                // because it only renders items currently visible on screen.
                ListView {
                    id: jsonListView
                    anchors.fill: parent
                    anchors.margins: 6
                    spacing: 4
                    clip: true
                    model: jsonModel

                    delegate: Rectangle {
                        width: jsonListView.width
                        height: 36
                        radius: 4

                        property bool hovered: false
                        color: hovered ? "#2a2d35" : "transparent"

                        Text {
                            // Map exactly to the C++ DisplayLabelRole string name
                            text: model.displayLabel 
                            color: "#e6e6e6"
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            font.family: "JetBrains Mono"
                            font.pixelSize: 13
                            elide: Text.ElideRight
                        }

                        MouseArea {
                            anchors.fill: parent
                            hoverEnabled: true

                            onEntered: parent.hovered = true
                            onExited: parent.hovered = false

                            onClicked: {
                                // 1. If it has nested children, run the on-the-fly expansion parser
                                if (model.hasChildren) {
                                    jsonHandler.expandJsonNode(model.rootIndex, model.rawSliceText)
                                }
                                // 2. Show the raw value on the right panel text screen
                                selectedJson = model.rawSliceText !== "" ? model.rawSliceText : model.displayLabel
                            }
                        }
                    }
                    
                    // Native scrollbar handling
                    ScrollBar.vertical: ScrollBar {
                        active: true
                    }
                }
            }

            // ---------------- RIGHT PANEL (INSPECTOR) ----------------
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#151515"

                ScrollView {
                    anchors.fill: parent
                    anchors.margins: 12

                    TextArea {
                        text: selectedJson
                        readOnly: true
                        wrapMode: Text.WordWrap 
                        font.family: "JetBrains Mono"
                        font.pixelSize: 13
                        color: "#dcdcdc"
                        selectByMouse: true

                        background: Rectangle {
                            color: "transparent"
                        }
                    }
                }
            }
        }

        // ---------------- FOOTER ----------------
        Rectangle {
            Layout.fillWidth: true
            height: 24
            color: "#1a1a1a"
            border.color: "#252525"

            Text {
                anchors.centerIn: parent
                text: "Virtual Cache Mode: " + jsonListView.count + " rows loaded"
                color: "#666666"
                font.pixelSize: 11
            }
        }
    }
}
