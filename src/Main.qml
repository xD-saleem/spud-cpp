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
    color: "#f5f5f5"

    property string selectedJson: ""
    property string activeJsonPath: "$."
    property string fileSizeString: "Size: ---"
    property string loadTimeString: "Load: ---"

    Component.onCompleted: {
        console.log("Auto loading JSON...")
        let testPath = "file:///home/slim/repos/saleem/cpp/Gigaroid/src/Parser/testdata/veryNested.json"
        jsonHandler.loadJson(testPath)
    }

    // ================= CONNECTIONS =================
    Connections {
        target: jsonHandler
        function onJsonLoaded(result) {
            selectedJson = result
        }
    }

    // ================= MENU =================
    menuBar: MenuBar {
        Menu {
            title: "File"
            MenuItem { text: "Open"; onTriggered: fileDialog.open() }
            MenuItem { text: "Exit"; onTriggered: Qt.quit() }
        }
    }

    FileDialog {
        id: fileDialog
        title: "Open JSON"
        nameFilters: ["JSON (*.json)"]
        onAccepted: jsonHandler.loadJson(selectedFile)
    }

    // ================= MAIN =================
    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ===== TOP BAR =====
        Rectangle {
            Layout.fillWidth: true
            height: 36
            color: "#eeeeee"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 6

                TextField {
                    id: searchField
                    Layout.fillWidth: true
                    placeholderText: "Search..."
                    onAccepted: jsonHandler.find(text)
                }
            }
        }

        // ===== TREE VIEW =====
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"

            ListView {
                id: jsonListView
                anchors.fill: parent
                model: jsonModel
                clip: true
                currentIndex: -1

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AlwaysOn
                }

                delegate: Rectangle {
                    id: row
                    width: jsonListView.width
                    height: 24

                    color: ListView.isCurrentItem
                           ? "#cce4f7"
                           : (index % 2 === 0 ? "#ffffff" : "#f7fbff")

                    RowLayout {
                        anchors.fill: parent
                        spacing: 4

                        // INDENT
                        Item {
                            width: 10 + (model.depth * 16)
                            height: 1
                        }

                        // EXPAND ICON
                        Text {
                            id: icon
                            width: 18
                            text: model.hasChildren ? "⊞" : ""
                            color: "#555"
                            font.pixelSize: 14
                            horizontalAlignment: Text.AlignHCenter
                        }

                        // LABEL
                        Text {
                            Layout.fillWidth: true
                            text: model.displayLabel
                            font.family: "Consolas"
                            font.pixelSize: 13
                            color: "#111"
                            elide: Text.ElideRight
                        }
                    }

                    // ROW SELECT
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            jsonListView.currentIndex = index

                            activeJsonPath = "$." + model.displayLabel

                            selectedJson = model.rawSliceText !== ""
                                    ? model.rawSliceText
                                    : model.displayLabel

                            console.log("Selected:", model.displayLabel)
                        }
                    }

                    // EXPAND CLICK AREA (LEFT ICON ONLY)
                    MouseArea {
                        anchors.left: parent.left
                        width: 40
                        height: parent.height
                        enabled: model.hasChildren

                        onClicked: {
                            console.log("Expand:", model.displayLabel)

                            jsonHandler.expandJsonNode(
                                index,
                                model.rootIndex,
                                model.rawSliceText,
                                model.depth
                            )
                        }
                    }
                }
            }
        }

        // ===== STATUS BAR =====
        Rectangle {
            Layout.fillWidth: true
            height: 22
            color: "#f0f0f0"

            Text {
                anchors.left: parent.left
                anchors.leftMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: activeJsonPath
                font.pixelSize: 12
            }
        }

        // ===== FOOTER =====
        Rectangle {
            Layout.fillWidth: true
            height: 22
            color: "#eaeaea"

            RowLayout {
                anchors.fill: parent

                Text {
                    text: "JSON"
                    Layout.preferredWidth: 60
                    horizontalAlignment: Text.AlignHCenter
                }

                Text {
                    text: fileSizeString
                    Layout.preferredWidth: 180
                }

                Item { Layout.fillWidth: true }

                Text {
                    text: loadTimeString
                    Layout.preferredWidth: 140
                }
            }
        }
    }
}
