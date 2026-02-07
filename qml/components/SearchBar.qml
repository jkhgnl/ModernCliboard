import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property alias text: input.text
    signal searchTextChanged(string text)

    implicitHeight: 44
    SystemPalette { id: sys }

    function faded(color, alpha) {
        return Qt.rgba(color.r, color.g, color.b, alpha)
    }

    Rectangle {
        anchors.fill: parent
        radius: 12
        color: sys.base
        border.color: sys.mid
        border.width: 1

        RowLayout {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 8

            Image {
                source: "qrc:/qt/qml/Cliboard/assets/icons/location-search.svg"
                width: 18
                height: 18
                fillMode: Image.PreserveAspectFit
                smooth: true
            }

            TextField {
                id: input
                Layout.fillWidth: true
                placeholderText: qsTr("Regex search: text or image tags")
                background: null
                color: sys.text
                placeholderTextColor: root.faded(sys.text, 0.5)
                font.pixelSize: 14
                onTextChanged: root.searchTextChanged(text)
            }
        }
    }
}
