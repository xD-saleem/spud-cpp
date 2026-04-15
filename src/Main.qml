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
    color: "#1e1e1e"

    property string selectedJson: ""

    // Populate model
    Connections {
        target: jsonHandler
        function onAddRow(offsets) {
            myModel.clear()
            for (var i = 0; i < offsets.length; i++) {
                myModel.append({
                    "name": "Row " + (i + 1),
                    "data": offsets[i]  
                })
            }
        }
    }

    FileDialog {
        id: fileDialog
        title: "Please choose a JSON file"
        nameFilters: ["JSON files (*.json)", "All files (*)"]
        onAccepted: {
            jsonHandler.loadJson(fileDialog.selectedFile)
        }
    }

    menuBar: MenuBar {
        Menu {
            title: "File"
            MenuItem { text: "Open JSON"; onTriggered: fileDialog.open() }
            MenuItem { text: "Exit"; onTriggered: Qt.quit() }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 6

        // --- SEARCH BAR ---
        Rectangle {
            Layout.fillWidth: true
            height: 44
            color: "#252526"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 8

                Label { text: "🔎"; color: "#ccc" }

                TextField {
                    Layout.fillWidth: true
                    placeholderText: "Search JSON..."
                    color: "white"
                    background: Rectangle { color: "#333"; radius: 4 }
                    onAccepted: jsonHandler.find(text)
                }
            }
        }

        // --- MAIN CONTENT ---
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true

            // LEFT: LIST
            ListView {
                id: myListView
                Layout.fillWidth: true
                Layout.preferredWidth: 400
                Layout.fillHeight: true
                clip: true

                model: ListModel { id: myModel }

                delegate: Rectangle {
                    width: myListView.width
                    height: 40
                    color: "#2a2a2a"

                    Text {
                        text: name
                        color: "white"
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.leftMargin: 10
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            // show full JSON
                            selectedJson = JSON.stringify(data, null, 2)
                        }
                    }
                }
            }

            // RIGHT: JSON VIEWER
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#1b1b1b"
                border.color: "#333"

                ScrollView {
                    anchors.fill: parent

                    TextArea {
                        text: selectedJson
                        readOnly: true
                        color: "#00ff90"
                        font.family: "monospace"
                        wrapMode: TextArea.NoWrap
                    }
                }
            }
        }

        // --- ADD ROW BUTTON ---
        Button {
            text: "Add New Row"
            Layout.alignment: Qt.AlignHCenter
            onClicked: {
                myModel.append({
                    "name": "New Entry",
                    "data": { "example": true }
                })
            }
        }
    }
}
