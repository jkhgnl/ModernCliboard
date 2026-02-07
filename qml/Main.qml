import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Basic as Basic
import QtQuick.Layouts

import "components"

ApplicationWindow {
    id: root
    width: 420
    height: 900
    visible: true
    title: qsTr("Modern Clipboard")
    color: sys.window

    SystemPalette { id: sys }
    property bool closeInProgress: false
    property bool minimizeInProgress: false
    property bool wasMinimized: false

    function animateHide() {
        if (closeInProgress) {
            return
        }
        closeInProgress = true
        hideAnim.restart()
    }

    function animateShow() {
        if (closeInProgress) {
            closeInProgress = false
        }
        if (contentItem) {
            contentItem.opacity = 0
        }
        showAnim.restart()
    }

    function animateMinimize() {
        if (minimizeInProgress) {
            return
        }
        minimizeInProgress = true
        minimizeAnim.restart()
    }

    Component.onCompleted: appController.setMainWindow(root)

    onClosing: function(close) {
        close.accepted = false
        animateHide()
    }

    onVisibleChanged: {
        if (visible) {
            animateShow()
        }
    }

    onWindowStateChanged: {
        if (windowState & Qt.WindowMinimized) {
            if (!minimizeInProgress) {
                wasMinimized = true
                showNormal()
                animateMinimize()
            }
        } else if (wasMinimized) {
            wasMinimized = false
            animateShow()
        }
    }

    ParallelAnimation {
        id: showAnim
        running: false
        NumberAnimation { target: root.contentItem; property: "opacity"; to: 1; duration: 350; easing.type: Easing.OutCubic }
    }

    SequentialAnimation {
        id: hideAnim
        running: false
        NumberAnimation { target: root.contentItem; property: "opacity"; to: 0; duration: 320; easing.type: Easing.InOutQuad }
        ScriptAction {
            script: {
                appController.hideWindow()
                if (root.contentItem) {
                    root.contentItem.opacity = 1
                }
                root.closeInProgress = false
            }
        }
    }

    SequentialAnimation {
        id: minimizeAnim
        running: false
        NumberAnimation { target: root.contentItem; property: "opacity"; to: 0; duration: 280; easing.type: Easing.InOutQuad }
        ScriptAction {
            script: {
                root.showMinimized()
                if (root.contentItem) {
                    root.contentItem.opacity = 1
                }
                root.minimizeInProgress = false
            }
        }
    }

    SettingsWindow {
        id: settingsWindow
        objectName: "settingsWindow"
    }

    Popup {
        id: tagsPopup
        parent: root.overlay
        modal: true
        focus: true
        closePolicy: Popup.NoAutoClose
        property string entryId: ""
        property var tags: []

        function openFor(id, list) {
            entryId = id
            tags = list || []
            var maxW = parent ? parent.width - 40 : 360
            var maxH = parent ? parent.height - 80 : 240
            width = Math.min(360, maxW)
            height = Math.min(240, maxH)
            if (parent) {
                x = Math.max(0, (parent.width - width) / 2)
                y = Math.max(0, (parent.height - height) / 2)
            } else {
                x = 0
                y = 0
            }
            open()
            forceActiveFocus()
        }

        background: Rectangle {
            radius: 12
            color: sys.base
            border.color: sys.mid
        }

        contentItem: ColumnLayout {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 10

            Keys.onEscapePressed: tagsPopup.close()

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Text {
                    text: qsTr("标签 (%1)").arg(tagsPopup.tags ? tagsPopup.tags.length : 0)
                    color: sys.text
                    font.pixelSize: 13
                    font.bold: true
                }

                Item { Layout.fillWidth: true }

                Basic.ToolButton {
                    width: 22
                    height: 22
                    background: Rectangle {
                        radius: 6
                        color: sys.base
                        border.color: sys.mid
                    }
                    contentItem: Text {
                        anchors.centerIn: parent
                        text: "×"
                        color: sys.text
                        font.pixelSize: 12
                    }
                    onClicked: tagsPopup.close()
                }
            }

            ScrollView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true

                Flow {
                    width: parent.width
                    spacing: 6
                    layoutDirection: Qt.LeftToRight

                    Repeater {
                        model: tagsPopup.tags ? tagsPopup.tags : []
                        delegate: Rectangle {
                            radius: 10
                            height: 22
                            color: sys.highlight
                            border.color: Qt.darker(sys.highlight, 1.2)
                            width: Math.min(tagAllText.implicitWidth + 22, 160)

                            Text {
                                id: tagAllText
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
                                onClicked: historyModel.removeTagFromId(tagsPopup.entryId, modelData)
                            }
                        }
                    }
                }
            }
        }
    }

    Popup {
        id: toastPopup
        parent: root.overlay
        modal: false
        focus: false
        closePolicy: Popup.NoAutoClose
        x: Math.max(0, (parent ? (parent.width - width) / 2 : 0))
        y: Math.max(0, (parent ? parent.height - height - 24 : 0))
        width: Math.min(260, parent ? parent.width - 40 : 260)
        height: 34
        property string message: ""

        function showMessage(text) {
            message = text
            open()
            toastTimer.restart()
        }

        background: Rectangle {
            radius: 10
            color: Qt.rgba(sys.windowText.r, sys.windowText.g, sys.windowText.b, 0.9)
        }

        contentItem: Text {
            anchors.centerIn: parent
            text: toastPopup.message
            color: sys.window
            font.pixelSize: 12
        }

        Timer {
            id: toastTimer
            interval: 1200
            onTriggered: toastPopup.close()
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Rectangle {
                width: 44
                height: 44
                radius: 12
                color: sys.base

                Image {
                    anchors.centerIn: parent
                    source: "qrc:/qt/qml/Cliboard/assets/icons/clipboard-typography.svg"
                    width: 22
                    height: 22
                    fillMode: Image.PreserveAspectFit
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2

                Text {
                    text: qsTr("Modern Clipboard")
                    color: sys.windowText
                    font.pixelSize: 20
                    font.bold: true
                }
                Text {
                    text: qsTr("Clipboard history for text and images")
                    color: Qt.rgba(sys.windowText.r, sys.windowText.g, sys.windowText.b, 0.6)
                    font.pixelSize: 12
                }
            }

            Basic.ToolButton {
                id: settingsButton
                width: 44
                height: 44
                onClicked: settingsWindow.openWindow()
                background: Rectangle {
                    radius: 12
                    color: sys.base
                }

                contentItem: Item {
                    width: 20
                    height: 20

                    Image {
                        id: gearIcon
                        anchors.centerIn: parent
                        source: "qrc:/qt/qml/Cliboard/assets/icons/gear-white.svg"
                        width: 20
                        height: 20
                        fillMode: Image.PreserveAspectFit
                        transformOrigin: Item.Center
                    }

                    HoverHandler {
                        id: gearHover
                        onHoveredChanged: {
                            if (hovered) {
                                gearSpin.restart()
                            }
                        }
                    }

                    SequentialAnimation {
                        id: gearSpin
                        running: false
                        NumberAnimation { target: gearIcon; property: "rotation"; from: 0; to: 25; duration: 180; easing.type: Easing.OutCubic }
                        NumberAnimation { target: gearIcon; property: "rotation"; from: 25; to: 0; duration: 220; easing.type: Easing.InOutCubic }
                    }
                }
            }
        }

        SearchBar {
            Layout.fillWidth: true
            onSearchTextChanged: function(value) { historyFilterModel.filterText = value }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 16
            color: sys.base
            border.color: sys.mid

            ListView {
                id: listView
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8
                clip: true
                model: historyFilterModel

                delegate: HistoryItem {
                    entryId: model.entryId
                    isImage: model.isImage
                    text: model.text
                    imagePath: model.imagePath
                    thumbPath: model.thumbPath
                    tags: model.tags
                    timestamp: model.timestamp
                    tagsPopup: tagsPopup
                    toastPopup: toastPopup
                }

                add: Transition {
                    NumberAnimation { properties: "opacity"; from: 0; to: 1; duration: 200 }
                    NumberAnimation { properties: "y"; from: 20; to: 0; duration: 200 }
                }
            }

            Item {
                anchors.centerIn: parent
                visible: listView.count === 0

                ColumnLayout {
                    spacing: 12
                    anchors.centerIn: parent

                    Image {
                        source: "qrc:/qt/qml/Cliboard/assets/icons/clipboard-typography.svg"
                        width: 48
                        height: 48
                        fillMode: Image.PreserveAspectFit
                    }
                    Text {
                        text: qsTr("No clipboard history yet")
                        color: sys.text
                        font.pixelSize: 14
                    }
                    Text {
                        text: qsTr("Copy text or images to get started")
                        color: Qt.rgba(sys.text.r, sys.text.g, sys.text.b, 0.6)
                        font.pixelSize: 11
                    }
                }
            }
        }
    }
}
