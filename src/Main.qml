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
    // Classic Background Canvas Style
    color: "#f5f5f5"

    property string selectedJson: ""
    property string activeJsonPath: "$."
    property string fileSizeString: "Size: 2,809,947,411"
    property string loadTimeString: "Load: 24925ms"

    Component.onCompleted: {
        console.log("Testing: Auto-loading JSON...")
        let testPath = "file:///home/slim/repos/saleem/cpp/Gigaroid/src/Parser/testdata/veryNested.json"
        jsonHandler.loadJson(testPath)
    }

    // ================= Connections =================
    Connections {
        target: jsonHandler
        function onJsonLoaded(result) {
            selectedJson = result;
        }
    }

    // ---------------- FILE DIALOG ----------------
    FileDialog {
        id: fileDialog
        title: "Open JSON file"
        nameFilters: ["JSON files (*.json)", "All files (*)"]
        onAccepted: jsonHandler.loadJson(selectedFile)
    }

    // ---------------- MENU BAR ----------------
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

    // ---------------- MAIN LAYOUT ----------------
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
                width: parent.width
                height: 1
                color: "#cccccc"
            }

            RowLayout {
                anchors.fill: parent
                anchors.margins: 4
                spacing: 6

                Button {
                    text: "Aa"
                    implicitWidth: 32
                    implicitHeight: 26
                    flat: true
                }
                Button {
                    text: ".*"
                    implicitWidth: 32
                    implicitHeight: 26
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
                    implicitWidth: 28
                    implicitHeight: 26
                }
                Button {
                    text: ">"
                    implicitWidth: 28
                    implicitHeight: 26
                }
            }
        }

        // ================= SYSTEM CENTRAL VIEWPORT =================
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#ffffff"

            ListView {
                id: jsonListView
                anchors.fill: parent
                clip: true
                model: jsonModel
                boundsBehavior: Flickable.StopAtBounds
                focus: true

                delegate: Rectangle {
                    id: rowContainer
                    width: jsonListView.width
                    height: 24

                    // Alternating background zebra stripes / Selection Highlight
                    color: model.index === jsonListView.currentIndex ? "#cce4f7" :
                           (model.index % 2 === 0 ? "#ffffff" : "#fafdff")

                    RowLayout {
                        anchors.fill: parent
                        spacing: 2
                        // Dynamic structural depth indentation spacer
                        Item {
                            Layout.preferredWidth: 12 + (model.depth * 16)
                            Layout.fillHeight: true                        }

                        // ================= TARGET 1: THE ACCORDION TOGGLE =================
                        Text {
                            id: toggleIcon
                            text: model.hasChildren ? (rowContainer.state === "expanded" ? "⊟" : "⊞") : " "
                            font.pixelSize: 14
                            color: "#777777"
                            Layout.preferredWidth: 16
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter

                            MouseArea {
                                anchors.fill: parent
                                enabled: model.hasChildren
                                onClicked: {
                                    if (rowContainer.state === "expanded") {
                                      // Toggle back to the default (collapsed) state
                                      rowContainer.state = ""
                                      console.log("Collapsing item at index: " + model.rootIndex)
                                      jsonHandler.collapseJsonNode(model.index, model.rootIndex, model.rawSliceText, model.depth)
                                    } else {
                                        rowContainer.state = "expanded"
                                        console.log("Expanding item at index: " + model.rootIndex)
                                        jsonHandler.expandJsonNode(model.index, model.rootIndex, model.rawSliceText, model.depth)
                                    }
                                }
                            }
                        }

                        // ================= TARGET 2: TEXT LINE CONTENT =================
                        Text {
                            Layout.fillWidth: true
                            text: model.displayLabel
                            color: "#000000"
                            font.family: "Consolas", "Monospace", "JetBrains Mono"
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    // ================= GLOBAL ROW SELECTION =================
                    // Anchored underneath the expansion icon button via z: -1 layer order
                    MouseArea {
                        anchors.fill: parent
                        z: -1
                        onClicked: {
                            console.log("Row index activated: " + model.index)
                            jsonListView.currentIndex = model.index
                            // Dynamically assemble data path string indicators
                            activeJsonPath = "$." + (model.rootIndex !== -1 ? "[" + model.rootIndex + "]" : "field")
                            // Map selected string content over to inspector panel target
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

                // Indicator Block 1: Format Mode
                Rectangle {
                    Layout.preferredWidth: 60
                    Layout.fillHeight: true
                    color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.centerIn: parent
                        text: "JSON"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#333333"
                    }
                }

                // Indicator Block 2: File Size String Monitor
                Rectangle {
                    Layout.preferredWidth: 160
                    Layout.fillHeight: true
                    color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.left: parent.left
                        anchors.leftMargin: 6
                        anchors.verticalCenter: parent.verticalCenter
                        text: fileSizeString
                        font.pixelSize: 11
                        color: "#333333"
                    }
                }

                // Middle Spacer Core
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                }

                // Indicator Block 3: Benchmark Execution Performance Speed Clock
                Rectangle {
                    Layout.preferredWidth: 140
                    Layout.fillHeight: true
                    color: "transparent"
                    border.color: "#d0d0d0"
                    Text {
                        anchors.left: parent.left
                        anchors.leftMargin: 6
                        anchors.verticalCenter: parent.verticalCenter
                        text: loadTimeString
                        font.pixelSize: 11
                        color: "#333333"
                    }
                }
            }
        }
    }
}
