import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property string entryId: ""
    property var tags: []
    property bool enabled: true
    property bool showTags: true
    property bool showInput: false

    function focusInput() {
        showInput = true
        tagInput.forceActiveFocus()
    }

    implicitHeight: (root.showTags ? tagsFlow.implicitHeight : 0) + inputRow.implicitHeight + 8
    SystemPalette { id: sys }

    Flow {
        id: tagsFlow
        width: parent.width
        spacing: 6
        visible: root.showTags

        Repeater {
            model: root.tags
            delegate: Rectangle {
                radius: 10
                height: 22
                color: sys.alternateBase
                border.color: sys.mid

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 6
                    spacing: 6

                    Text {
                        text: modelData
                        color: sys.text
                        font.pixelSize: 12
                    }

                    ToolButton {
                        text: "×"
                        visible: root.enabled
                        font.pixelSize: 12
                        background: null
                        onClicked: historyModel.removeTagFromId(root.entryId, modelData)
                    }
                }
            }
        }
    }

    RowLayout {
        id: inputRow
        anchors.top: tagsFlow.bottom
        anchors.topMargin: 6
        spacing: 6
        visible: root.enabled && root.showInput

        Image {
            source: "qrc:/qt/qml/Cliboard/assets/icons/tag-plus.svg"
            width: 16
            height: 16
            fillMode: Image.PreserveAspectFit
        }

        TextField {
            id: tagInput
            Layout.fillWidth: true
            placeholderText: qsTr("Add tag")
            background: null
            color: sys.text
            placeholderTextColor: Qt.rgba(sys.text.r, sys.text.g, sys.text.b, 0.5)
            font.pixelSize: 12
            onAccepted: {
                var tag = text.trim()
                if (tag.length === 0) {
                    return
                }
                historyModel.addTagToId(root.entryId, tag)
                text = ""
                root.showInput = false
            }
        }
    }
}
