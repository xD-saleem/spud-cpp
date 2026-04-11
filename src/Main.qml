import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick
import QtQuick.Dialogs

ApplicationWindow {
    id: window
    visible: true
    width: 1300
    height: 820
    title: "JSON Studio"
    color: "#1e1e1e"

    property string loadedFile: ""


   Connections {
          target: jsonHandler
          function onAddRows(offsets) {
            console.log("Received offsets:", offsets.length)

            myModel.clear()

            for (var i = 0; i < offsets.length; i++) {
                myModel.append({
                    "name": "Row " + (i + 1),
                    "offset": offsets[i]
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
        background: Rectangle { color: "#2d2d2d" }
        Menu {
            title: "File"
            MenuItem {
                text: "Open JSON"
                onTriggered: fileDialog.open()
            }
            MenuItem { text: "Exit"; onTriggered: Qt.quit() }
        }

        Menu {
            title: "Edit"
            MenuItem { text: "Find" }
            MenuItem { text: "Copy" }
        }

        Menu {
            title: "View"
            MenuItem { text: "Expand All" }
            MenuItem { text: "Collapse All" }
        }

        Menu {
            title: "Help"
            MenuItem { text: "About" }
        }
    }

    ColumnLayout {
    anchors.fill: parent
    spacing: 0

    // --- SEARCH BAR SECTION ---
    Rectangle {
        Layout.fillWidth: true
        height: 44
        color: "#252526"

        RowLayout {
            anchors.fill: parent
            anchors.margins: 8
            Label { text: "🔎"; color: "#cccccc"; font.pixelSize: 18 }
            TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Search JSON..."
                color: "white"
                background: Rectangle { radius: 4; color: "#333" }
                onAccepted: {
                  console.log("User typed:", text)
                  jsonHandler.find(text)
                }
            }

            Button { text: "↑"; width: 36 }
            Button { text: "↓"; width: 36 }
        }
    }

    ListView {
        id: myListView
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true

        model: ListModel { id: myModel }

        delegate: RowLayout {
            width: myListView.width
            height: 40
            Text {
                text: "Item: " + model.name
                color: "white"
                leftPadding: 10
            }
            MouseArea {
              anchors.fill: parent
              onClicked: {
                console.log("Clicked:", model.name)
                jsonHandler.loadSelectedJson(model.name);
              }
          }
      }
    }

    Button {
        text: "Add New Row"
        Layout.alignment: Qt.AlignHCenter
        Layout.bottomMargin: 10
        onClicked: myModel.append({ "name": "New Entry" })
    }
  }
}
