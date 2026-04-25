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
            console.log("@@@@@@@@ ", offsets.length);
            for (var i = 0; i < offsets.length; i++) {
                myModel.append({
                    "name": offsets[i]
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
        anchors.fill: parent

        ListView {
            id: myListView
            Layout.preferredWidth: 400
            Layout.fillHeight: true

            model: ListModel {
                id: myModel
                // ListElement { name: "Item 1"; json: '{"id":1}' }
                // ListElement { name: "Item 2"; json: '{"id":2}' }
            }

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
                      jsonHandler.getOffset(name)
                      jsonHandler.loadSelectedJson(name)
                    }
                }
            }
        }

        TextArea {
            Layout.fillWidth: true
            Layout.fillHeight: true
            text: selectedJson
            readOnly: true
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
