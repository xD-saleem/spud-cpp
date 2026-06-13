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

            // ---------------- LEFT PANEL (VIRTUAL VIEWPORT) ----------------
            Rectangle {
                id: viewport
                Layout.preferredWidth: 380
                Layout.fillHeight: true
                color: "#1f1f1f"
                border.color: "#2a2a2a"

                Column {
                    anchors.fill: parent
                    anchors.margins: 6
                    spacing: 6

                    Repeater {
                        model: jsonModel

                        delegate: Rectangle {
                            width: viewport.width
                            height: 40
                            radius: 6

                            property bool hovered: false

                            color: hovered ? "#2a2d35" : "transparent"
                            border.color: "transparent"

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
                                    jsonHandler.loadSelectedJson(name)
                                }
                            }
                        }
                    }
                }

                // ---------------- SCROLL CONTROL ----------------
                WheelHandler {
                    onWheel: function(event) {
                        if (event.angleDelta.y < 0) {
                            jsonModel.scrollDown()
                        } else {
                            jsonModel.scrollUp()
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

                  wrapMode: Text.WordWrap 

                  horizontalAlignment: Text.AlignHCenter
                  verticalAlignment: Text.AlignVCenter

                  font.family: "JetBrains Mono"
                  font.pixelSize: 12
                  color: "#dcdcdc"

                  background: Rectangle {
                      color: "transparent"
                  }
              }
          }
        }

        // ---------------- FOOTER ----------------
        Text {
            Layout.alignment: Qt.AlignHCenter
            text: "End of dataset"
            color: "#666"
            font.pixelSize: 11
            padding: 6
        }
    }
}

