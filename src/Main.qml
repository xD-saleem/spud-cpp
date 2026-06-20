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

    // Background Style
    color: "#f5f5f5" 

    property string selectedJson: ""
    property string activeJsonPath: "$."
    property string fileSizeString: "Size: 2,809,947,411"
    property string loadTimeString: "Load: 24925ms"

    Component.onCompleted: {
        console.log("Testing: Auto-loading JSON...")
        let testPath = "file:///home/slim/repos/saleem/cpp/Gigaroid/test.json"
        jsonHandler.loadJson(testPath)
    }

    Connections {
        target: jsonHandler
        function onJsonLoaded(result) {
            selectedJson = result;
        }
    }

    FileDialog {
        id: fileDialog
        title: "Open JSON file"
        nameFilters: ["JSON files (*.json)", "All files (*)"]
        onAccepted: jsonHandler.loadJson(selectedFile)
    }

    menuBar: MenuBar {
        Menu {
            title: "File"
            MenuItem { text: "Open JSON"; onTriggered: fileDialog.open() }
            MenuSeparator {}
            MenuItem { text: "Exit"; onTriggered: Qt.quit() }
        }
        Menu { title: "Edit" }
        Menu { title: "View" }
        Menu { title: "Help" }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ================= TOOLBAR & SEARCH BAR =================
        Rectangle {
            Layout.fillWidth: true
            height: 38
            color: "#eeeeee"
            
            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width; height: 1; color: "#cccccc"
            }

            RowLayout {
                anchors.fill: parent
                anchors.margins: 4
                spacing: 6

                Button {
                    text: "Aa"
                    implicitWidth: 32; implicitHeight: 26
                    flat: true
                }
                Button {
                    text: ".*"
                    implicitWidth: 32; implicitHeight: 26
                    flat: true
                }

                TextField {
                    id: searchField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 26
                    placeholderText: "Find"
                    color: "#000000"
                    font.pixelSize: 13
                    selectByMouse: true

                    background: Rectangle {
                        color: "#ffffff"
                        border.color: "#b0b0b0"
                        border.width: 1
                    }
                    onAccepted: jsonHandler.find(text)
                }

                Button {
                    text: "<"
                    implicitWidth: 28; implicitHeight: 26
                }
                Button {
                    text: ">"
                    implicitWidth: 28; implicitHeight: 26
                }
            }
        }

        // ================= SYSTEM CENTRAL TREE VIEWPORT =================
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#ffffff" // Pure white canvas sheet look

            ListView {
                id: jsonListView
                anchors.fill: parent
                clip: true
                model: jsonModel
                boundsBehavior: Flickable.StopAtBounds

                delegate: Rectangle {
                    id: rowContainer
                    width: jsonListView.width
                    height: 24 // Compact dense rows
                    
                    // Alternating background zebra stripes
                    color: model.index === jsonListView.currentIndex ? "#cce4f7" : 
                           (model.index % 2 === 0 ? "#ffffff" : "#fafdff")

                    RowLayout {
                        anchors.fill: parent
                        spacing: 2
                        
                        // Dynamic Indentation spacing block
                        Item {
                            // If your model tracks depth level, replace 0 with model.depth * 16
                            // For now using fallback root structural offset alignment
                            Layout.preferredWidth: (model.rootIndex === -1 ? 28 : 12) 
                            Layout.fillHeight: true
                        }

                        // Tree Toggle Glyph Button ([+] / [-])
                        Text {
                            text: model.hasChildren ? (rowContainer.state === "expanded" ? "⊟" : "⊞") : " "
                            font.pixelSize: 14
                            color: "#777777"
                            Layout.preferredWidth: 16
                            horizontalAlignment: Text.AlignHCenter
                            
                            MouseArea {
                                anchors.fill: parent
                                enabled: model.hasChildren
                                onClicked: {
                                    if (rowContainer.state === "expanded") {
                                        rowContainer.state = ""
                                        // Optional: Add logic here to clear collapsed subset items
                                    } else {
                                        rowContainer.state = "expanded"
                                        jsonHandler.expandJsonNode(model.rootIndex, model.rawSliceText)
                                    }
                                }
                            }
                        }

                        // Node JSON Content Payload Text Line
                        Text {
                            Layout.fillWidth: true
                            text: model.displayLabel
                            color: "#000000" // High density solid black ink
                            font.family: "Consolas", "Monospace", "JetBrains Mono"
                            font.pixelSize: 13
                            elide: Text.ElideRight
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        // Prevents overriding arrow click target layout
                        propagateComposedEvents: true 
                        onClicked: {
                            jsonListView.currentIndex = model.index
                            activeJsonPath = "$." + (model.rootIndex !== -1 ? "[" + model.rootIndex + "]" : "field")
                            selectedJson = model.rawSliceText !== "" ? model.rawSliceText : model.displayLabel
                        }
                    }
                }

                ScrollBar.vertical: ScrollBar {
                    id: verticalScrollBar
                    active: true
                    policy: ScrollBar.AlwaysOn
                }
            }
        }

        // ================= PATH TRACKING HEADER =================
        Rectangle {
            Layout.fillWidth: true
            height: 22
            color: "#f0f0f0"
            border.color: "#d0d0d0"
            border.width: 1

            Text {
                anchors.left: parent.left
                anchors.leftMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: activeJsonPath
                color: "#000000"
                font.family: "Consolas", "Monospace"
                font.pixelSize: 12
            }
        }

        // ================= DADROIT CLASSIC METRICS FOOTER =================
        Rectangle {
            Layout.fillWidth: true
            height: 22
            color: "#f0f0f0"

            RowLayout {
                anchors.fill: parent
                spacing: 0

                // Field 1: Mode
                Rectangle {
                    Layout.preferredWidth: 60; Layout.fillHeight: true; color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.centerIn: parent; text: "JSON"
                        font.bold: true; font.pixelSize: 11; color: "#333333"
                    }
                }

                // Field 2: Size Monitor
                Rectangle {
                    Layout.preferredWidth: 160; Layout.fillHeight: true; color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.left: parent.left; anchors.leftMargin: 6
                        anchors.verticalCenter: parent.verticalCenter
                        text: fileSizeString
                        font.pixelSize: 11; color: "#333333"
                    }
                }

                // Field 3: Spacer Filler
                Item { Layout.fillWidth: true; Layout.fillHeight: true }

                // Field 4: Clock Execution Speed Benchmark
                Rectangle {
                    Layout.preferredWidth: 140; Layout.fillHeight: true; color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.left: parent.left; anchors.leftMargin: 6
                        anchors.verticalCenter: parent.verticalCenter
                        text: loadTimeString
                        font.pixelSize: 11; color: "#333333"
                    }
                }
            }
        }
    }
}
