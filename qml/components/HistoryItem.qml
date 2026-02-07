import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Basic as Basic
import QtQuick.Layouts
import QtQuick.Window

Item {
    id: root
    width: ListView.view ? ListView.view.width : 600
    property string entryId
    property bool isImage
    property string text
    property string thumbPath
    property url imagePath
    property var tags
    property var tagsPopup
    property var toastPopup
    property var timestamp
    property bool expanded: false
    property bool showExpand: !root.isImage
        && fullTextMeasure.width > 0
        && fullTextMeasure.lineCount > 2

    implicitHeight: card.implicitHeight + 12
    SystemPalette { id: sys }

    onTextChanged: expanded = false
    onTagsChanged: {
        if (root.tagsPopup && root.tagsPopup.visible && root.tagsPopup.entryId === root.entryId) {
            root.tagsPopup.tags = root.tags
        }
    }

    function isInteractiveItem(item) {
        var current = item
        while (current && current !== card) {
            if (current.objectName === "interactive") {
                return true
            }
            current = current.parent
        }
        return false
    }

    Rectangle {
        id: card
        anchors.horizontalCenter: parent.horizontalCenter
        width: parent.width - 24
        radius: 14
        color: sys.base
        border.color: sys.mid
        border.width: 1
        implicitHeight: content.implicitHeight + 24

        Behavior on border.color {
            ColorAnimation { duration: 180 }
        }

        HoverHandler {
            id: cardHover
            onHoveredChanged: {
                card.border.color = hovered ? Qt.darker(sys.highlight, 1.2) : sys.mid
            }
        }

        ColumnLayout {
            id: content
            anchors.fill: parent
            anchors.margins: 12
            spacing: 10
            z: 1

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                Rectangle {
                    width: 48
                    height: 48
                    radius: 12
                    color: root.isImage ? sys.alternateBase : sys.base

                    Image {
                        anchors.centerIn: parent
                        source: root.isImage ? root.thumbPath : "qrc:/qt/qml/Cliboard/assets/icons/clipboard-typography.svg"
                        width: root.isImage ? 40 : 20
                        height: root.isImage ? 40 : 20
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.minimumWidth: 0
                    spacing: 6

                    Item {
                        id: textBlock
                        Layout.fillWidth: true
                        visible: !root.isImage
                        Layout.preferredHeight: textItem.implicitHeight

                        Text {
                            id: textItem
                            width: parent.width
                            text: root.text
                            color: sys.text
                            font.pixelSize: 14
                            textFormat: Text.PlainText
                            wrapMode: Text.Wrap
                            elide: root.expanded ? Text.ElideNone : Text.ElideRight
                            maximumLineCount: root.expanded ? 0 : 2
                        }

                        Text {
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            text: "..."
                            color: Qt.rgba(sys.text.r, sys.text.g, sys.text.b, 0.7)
                            font.pixelSize: 12
                            visible: root.showExpand && !root.expanded
                        }

                        MouseArea {
                            anchors.fill: parent
                            acceptedButtons: Qt.LeftButton | Qt.RightButton
                            onPressed: function(mouse) {
                                if (mouse.button === Qt.RightButton && root.expanded) {
                                    root.expanded = false
                                    return
                                }
                                if (mouse.button === Qt.LeftButton) {
                                    if (root.showExpand && !root.expanded) {
                                        root.expanded = true
                                        return
                                    }
                                    clipboardManager.copyEntry(root.entryId)
                                }
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        visible: root.isImage
                        spacing: 8

                        Text {
                            id: imageTitle
                            text: qsTr("Image")
                            color: sys.text
                            font.pixelSize: 14
                            textFormat: Text.PlainText
                        }

                        Item { Layout.fillWidth: true }

                        Row {
                            id: tagRow
                            objectName: "interactive"
                            spacing: 6
                            visible: (root.tags && root.tags.length > 0)

                            Repeater {
                                model: root.tags ? root.tags.slice(0, 3) : []
                                delegate: Rectangle {
                                    radius: 10
                                    height: 20
                                    color: sys.highlight
                                    border.color: Qt.darker(sys.highlight, 1.2)
                                    width: Math.min(tagText.implicitWidth + 12, 120)

                                    Text {
                                        id: tagText
                                        anchors.centerIn: parent
                                        text: modelData
                                        color: sys.highlightedText
                                        font.pixelSize: 11
                                        elide: Text.ElideRight
                                        maximumLineCount: 1
                                    }

                                    Basic.ToolButton {
                                        width: 14
                                        height: 14
                                        anchors.top: parent.top
                                        anchors.right: parent.right
                                        anchors.topMargin: -4
                                        anchors.rightMargin: -4
                                        background: Rectangle {
                                            radius: 7
                                            color: sys.base
                                            border.color: sys.mid
                                        }
                                        contentItem: Text {
                                            anchors.centerIn: parent
                                            text: "×"
                                            color: sys.text
                                            font.pixelSize: 10
                                        }
                                        onClicked: historyModel.removeTagFromId(root.entryId, modelData)
                                    }
                                }
                            }

                            Rectangle {
                                id: moreTagsButton
                                objectName: "interactive"
                                width: 24
                                height: 20
                                radius: 10
                                visible: root.isImage && root.tags && root.tags.length > 3
                                color: sys.base
                                border.color: sys.mid
                                Behavior on color { ColorAnimation { duration: 120 } }

                                Text {
                                    anchors.centerIn: parent
                                    text: "..."
                                    color: sys.text
                                    font.pixelSize: 12
                                    opacity: hoverHandler.hovered ? 1.0 : 0.8
                                }

                                HoverHandler {
                                    id: hoverHandler
                                    onHoveredChanged: {
                                        moreTagsButton.color = hovered ? Qt.lighter(sys.base, 1.15) : sys.base
                                    }
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    acceptedButtons: Qt.LeftButton
                                    onClicked: {
                                        if (root.toastPopup) {
                                            root.toastPopup.showMessage("... clicked")
                                        }
                                        if (root.tagsPopup) {
                                            root.tagsPopup.openFor(root.entryId, root.tags)
                                            if (root.toastPopup) {
                                                root.toastPopup.showMessage("Tags popup opened")
                                            }
                                        } else if (root.toastPopup) {
                                            root.toastPopup.showMessage("Tags popup not available")
                                        }
                                    }
                                }
                            }
                        }
                    }

                    Text {
                        Layout.fillWidth: true
                        text: Qt.formatDateTime(root.timestamp, "yyyy-MM-dd HH:mm:ss")
                        color: Qt.rgba(sys.text.r, sys.text.g, sys.text.b, 0.6)
                        font.pixelSize: 11
                        elide: Text.ElideRight
                    }
                }
            }

            Text {
                id: fullTextMeasure
                visible: false
                width: textItem.width
                text: root.text
                font.pixelSize: textItem.font.pixelSize
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
            }

            TagEditor {
                id: tagEditor
                width: parent.width
                entryId: root.entryId
                tags: root.tags
                enabled: root.isImage
                visible: root.isImage
                showTags: false
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                objectName: "interactive"

                Basic.ToolButton {
                    id: copyButton
                    width: 28
                    height: 28
                    hoverEnabled: true
                    background: Rectangle {
                        radius: 8
                        color: copyButton.hovered ? Qt.lighter(sys.base, 1.2) : sys.base
                        border.color: copyButton.hovered ? Qt.darker(sys.highlight, 1.1) : sys.mid
                    }
                    contentItem: Image {
                        source: "qrc:/qt/qml/Cliboard/assets/icons/copy.svg"
                        width: 16
                        height: 16
                        anchors.centerIn: parent
                        fillMode: Image.PreserveAspectFit
                    }
                    onClicked: clipboardManager.copyEntry(root.entryId)
                }

                Basic.ToolButton {
                    id: deleteButton
                    width: 28
                    height: 28
                    hoverEnabled: true
                    background: Rectangle {
                        radius: 8
                        color: deleteButton.hovered ? Qt.lighter(sys.base, 1.2) : sys.base
                        border.color: deleteButton.hovered ? Qt.darker(sys.highlight, 1.1) : sys.mid
                    }
                    contentItem: Image {
                        source: "qrc:/qt/qml/Cliboard/assets/icons/trash.svg"
                        width: 16
                        height: 16
                        anchors.centerIn: parent
                        fillMode: Image.PreserveAspectFit
                    }
                    onClicked: historyModel.removeById(root.entryId)
                }

                Basic.ToolButton {
                    id: addTagInline
                    width: 28
                    height: 28
                    hoverEnabled: true
                    visible: root.isImage
                    background: Rectangle {
                        radius: 8
                        color: addTagInline.hovered ? Qt.lighter(sys.base, 1.2) : sys.base
                        border.color: addTagInline.hovered ? Qt.darker(sys.highlight, 1.1) : sys.mid
                    }
                    contentItem: Image {
                        anchors.centerIn: parent
                        source: "qrc:/qt/qml/Cliboard/assets/icons/tag-plus.svg"
                        width: 16
                        height: 16
                        fillMode: Image.PreserveAspectFit
                    }
                    onClicked: tagEditor.focusInput()
                }

                Item { Layout.fillWidth: true }

                Basic.ToolButton {
                    id: previewButton
                    width: 52
                    height: 28
                    hoverEnabled: true
                    visible: root.isImage
                    background: Rectangle {
                        radius: 8
                        color: previewButton.hovered ? Qt.lighter(sys.base, 1.2) : sys.base
                        border.color: previewButton.hovered ? Qt.darker(sys.highlight, 1.1) : sys.mid
                    }
                    contentItem: Text {
                        anchors.centerIn: parent
                        text: qsTr("预览")
                        color: sys.text
                        font.pixelSize: 12
                    }
                    onClicked: imageWindow.showPreview()
                }

                Basic.ToolButton {
                    id: expandButton
                    width: 52
                    height: 28
                    hoverEnabled: true
                    visible: root.showExpand
                    background: Rectangle {
                        radius: 8
                        color: expandButton.hovered ? Qt.lighter(sys.base, 1.2) : sys.base
                        border.color: expandButton.hovered ? Qt.darker(sys.highlight, 1.1) : sys.mid
                    }
                    contentItem: Text {
                        anchors.centerIn: parent
                        text: root.expanded ? qsTr("收起") : qsTr("展开")
                        color: sys.text
                        font.pixelSize: 12
                    }
                    onClicked: root.expanded = !root.expanded
                }
            }
        }
    }

    Window {
        id: imageWindow
        visible: false
        title: qsTr("图片预览")
        width: 640
        height: 480
        color: sys.window
        property real zoom: 1.0

        function showPreview() {
            visible = true
            raise()
            requestActivate()
        }

        function updateWindowSize() {
            var padding = 24
            var targetWidth = previewImage.implicitWidth * zoom + padding
            var targetHeight = previewImage.implicitHeight * zoom + padding
            var maxWidth = Screen.width * 0.9
            var maxHeight = Screen.height * 0.9
            width = Math.min(maxWidth, Math.max(320, targetWidth))
            height = Math.min(maxHeight, Math.max(240, targetHeight))
        }

        Flickable {
            id: previewFlick
            anchors.fill: parent
            contentWidth: previewImage.implicitWidth * imageWindow.zoom + 24
            contentHeight: previewImage.implicitHeight * imageWindow.zoom + 24
            clip: true

            Image {
                id: previewImage
                x: 12
                y: 12
                source: root.imagePath
                sourceSize: Qt.size(0, 0)
                width: implicitWidth
                height: implicitHeight
                fillMode: Image.Pad
                smooth: true
                scale: imageWindow.zoom
                transformOrigin: Item.TopLeft
                onStatusChanged: {
                    if (status === Image.Ready) {
                        imageWindow.updateWindowSize()
                    }
                }
            }

            WheelHandler {
                acceptedDevices: PointerDevice.Mouse
                onWheel: function(wheel) {
                    var delta = wheel.angleDelta.y
                    if (delta === 0) {
                        return
                    }
                    var factor = delta > 0 ? 1.1 : 0.9
                    imageWindow.zoom = Math.max(0.1, Math.min(6.0, imageWindow.zoom * factor))
                }
            }
        }
    }
}
