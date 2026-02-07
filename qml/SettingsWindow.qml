import QtQuick
import QtQuick.Controls.Basic as Basic
import QtQuick.Layouts

Window {
    id: root
    width: 420
    height: 560
    visible: false
    title: qsTr("Settings")

    readonly property color strongText: "#f5f7ff"
    readonly property color mutedText: "#b7c3dd"
    readonly property color panelColor: "#0b111e"
    readonly property color fieldColor: "#131c2d"
    readonly property color fieldBorder: "#2a3a59"

    property string pendingLanguage: "zh-CN"
    property int pendingHistoryLimit: 200
    property bool pendingPauseListening: false
    property bool pendingAutoStart: false
    property bool pendingRegexCaseInsensitive: true
    property bool pendingHotkeyEnabled: false
    property string pendingHotkeySequence: ""
    property bool confirmCloseVisible: false

    function isDirty() {
        return pendingLanguage !== settingsManager.language
            || pendingHistoryLimit !== settingsManager.historyLimit
            || pendingPauseListening !== settingsManager.pauseListening
            || pendingAutoStart !== settingsManager.autoStartEnabled
            || pendingRegexCaseInsensitive !== settingsManager.regexCaseInsensitive
            || pendingHotkeyEnabled !== settingsManager.hotkeyEnabled
            || pendingHotkeySequence !== settingsManager.hotkeySequence
    }

    function syncFromSettings() {
        pendingLanguage = settingsManager.language
        pendingHistoryLimit = settingsManager.historyLimit
        pendingPauseListening = settingsManager.pauseListening
        pendingAutoStart = settingsManager.autoStartEnabled
        pendingRegexCaseInsensitive = settingsManager.regexCaseInsensitive
        pendingHotkeyEnabled = settingsManager.hotkeyEnabled
        pendingHotkeySequence = settingsManager.hotkeySequence
    }

    function applyChanges() {
        settingsManager.language = pendingLanguage
        settingsManager.historyLimit = pendingHistoryLimit
        settingsManager.pauseListening = pendingPauseListening
        settingsManager.autoStartEnabled = pendingAutoStart
        settingsManager.regexCaseInsensitive = pendingRegexCaseInsensitive
        settingsManager.hotkeyEnabled = pendingHotkeyEnabled
        settingsManager.hotkeySequence = pendingHotkeySequence
    }

    function openWindow() {
        syncFromSettings()
        confirmCloseVisible = false
        visible = true
        raise()
        requestActivate()
    }

    color: panelColor

    onClosing: function(close) {
        if (isDirty()) {
            close.accepted = false
            confirmCloseVisible = true
            return
        }
        close.accepted = true
    }

    Rectangle {
        anchors.fill: parent
        color: "transparent"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 16

            RowLayout {
                spacing: 8
                Image {
                    source: "qrc:/qt/qml/Cliboard/assets/icons/gear.svg"
                    width: 18
                    height: 18
                    fillMode: Image.PreserveAspectFit
                }
                Text {
                    text: qsTr("Settings")
                    color: root.strongText
                    font.pixelSize: 18
                    font.bold: true
                }
            }

            Rectangle { height: 1; color: "#1e2a40"; Layout.fillWidth: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Language"); color: root.strongText; font.pixelSize: 13 }
                Basic.ComboBox {
                    id: languageBox
                    Layout.fillWidth: true
                    model: [qsTr("Chinese"), qsTr("English")]
                    currentIndex: pendingLanguage === "en-US" ? 1 : 0
                    onActivated: pendingLanguage = (currentIndex === 1 ? "en-US" : "zh-CN")
                    background: Rectangle { radius: 8; color: root.fieldColor; border.color: root.fieldBorder }
                    contentItem: Text {
                        text: languageBox.displayText
                        color: root.strongText
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                        leftPadding: 8
                    }
                    indicator: Rectangle {
                        width: 26
                        height: 26
                        radius: 6
                        color: root.fieldColor
                        border.color: root.fieldBorder
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.right: parent.right
                        anchors.rightMargin: 4
                        Text { text: "?"; anchors.centerIn: parent; color: root.strongText }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("History limit"); color: root.strongText; font.pixelSize: 13 }
                Basic.SpinBox {
                    id: historySpin
                    from: 50
                    to: 2000
                    stepSize: 50
                    value: pendingHistoryLimit
                    Layout.fillWidth: true
                    onValueChanged: pendingHistoryLimit = value
                    editable: true
                    contentItem: TextInput {
                        text: historySpin.textFromValue(historySpin.value, historySpin.locale)
                        color: root.strongText
                        horizontalAlignment: Qt.AlignHCenter
                        verticalAlignment: Qt.AlignVCenter
                        selectByMouse: true
                    }
                    up.indicator: Rectangle {
                        color: root.fieldColor
                        border.color: root.fieldBorder
                        implicitWidth: 28
                        implicitHeight: 18
                        Text { text: "▲"; anchors.centerIn: parent; color: root.strongText }
                    }
                    down.indicator: Rectangle {
                        color: root.fieldColor
                        border.color: root.fieldBorder
                        implicitWidth: 28
                        implicitHeight: 18
                        Text { text: "▼"; anchors.centerIn: parent; color: root.strongText }
                    }
                    background: Rectangle { radius: 8; color: root.fieldColor; border.color: root.fieldBorder }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Pause clipboard listening"); color: root.strongText; font.pixelSize: 13 }
                Item { Layout.fillWidth: true }
                Basic.Switch {
                    checked: pendingPauseListening
                    onToggled: pendingPauseListening = checked
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Enable auto-start (Windows)"); color: root.strongText; font.pixelSize: 13 }
                Item { Layout.fillWidth: true }
                Basic.Switch {
                    checked: pendingAutoStart
                    onToggled: pendingAutoStart = checked
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Case-insensitive regex"); color: root.strongText; font.pixelSize: 13 }
                Item { Layout.fillWidth: true }
                Basic.Switch {
                    checked: pendingRegexCaseInsensitive
                    onToggled: pendingRegexCaseInsensitive = checked
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Enable global hotkey"); color: root.strongText; font.pixelSize: 13 }
                Item { Layout.fillWidth: true }
                Basic.Switch {
                    checked: pendingHotkeyEnabled
                    onToggled: pendingHotkeyEnabled = checked
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: qsTr("Hotkey"); color: root.strongText; font.pixelSize: 13 }
                Rectangle {
                    id: hotkeyField
                    Layout.fillWidth: true
                    height: 34
                    radius: 8
                    color: root.fieldColor
                    border.color: root.fieldBorder
                    focus: true

                    Text {
                        id: hotkeyText
                        anchors.centerIn: parent
                        text: pendingHotkeySequence.length > 0 ? pendingHotkeySequence : qsTr("Press keys...")
                        color: pendingHotkeySequence.length > 0 ? root.strongText : root.mutedText
                        font.pixelSize: 12
                    }

                    Keys.onPressed: function(event) {
                        var parts = []
                        if (event.modifiers & Qt.ControlModifier) parts.push("Ctrl")
                        if (event.modifiers & Qt.AltModifier) parts.push("Alt")
                        if (event.modifiers & Qt.ShiftModifier) parts.push("Shift")
                        if (event.modifiers & Qt.MetaModifier) parts.push("Win")

                        var keyName = ""
                        if (event.key >= Qt.Key_F1 && event.key <= Qt.Key_F24) {
                            keyName = "F" + (event.key - Qt.Key_F1 + 1)
                        } else if (event.key >= Qt.Key_0 && event.key <= Qt.Key_9) {
                            keyName = String.fromCharCode(event.key)
                        } else if (event.key >= Qt.Key_A && event.key <= Qt.Key_Z) {
                            keyName = String.fromCharCode(event.key)
                        } else if (event.key === Qt.Key_Space) {
                            keyName = "Space"
                        } else if (event.key === Qt.Key_Tab) {
                            keyName = "Tab"
                        }

                        if (keyName.length > 0) {
                            parts.push(keyName)
                            pendingHotkeySequence = parts.join("+")
                        }
                        event.accepted = true
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: hotkeyField.forceActiveFocus()
                    }
                }
            }

            Text {
                text: qsTr("Hotkey is off by default. Provide a key combo and enable it to activate.")
                wrapMode: Text.Wrap
                color: root.mutedText
                font.pixelSize: 11
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                Item { Layout.fillWidth: true }
                Basic.Button {
                    text: qsTr("Apply")
                    background: Rectangle { radius: 8; color: root.fieldColor; border.color: root.fieldBorder }
                    contentItem: Text { text: qsTr("Apply"); color: root.strongText; font.pixelSize: 12 }
                    onClicked: applyChanges()
                }
                Basic.Button {
                    text: qsTr("Save")
                    background: Rectangle { radius: 8; color: "#24344f"; border.color: root.fieldBorder }
                    contentItem: Text { text: qsTr("Save"); color: root.strongText; font.pixelSize: 12 }
                    onClicked: {
                        applyChanges()
                        root.visible = false
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: confirmCloseVisible
        color: "#000000"; opacity: 0.55
        MouseArea { anchors.fill: parent }
    }

    Rectangle {
        width: parent.width - 40
        height: 140
        radius: 12
        color: root.fieldColor
        border.color: root.fieldBorder
        anchors.centerIn: parent
        visible: confirmCloseVisible

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

            Text {
                text: qsTr("Unsaved changes")
                color: root.strongText
                font.pixelSize: 14
                font.bold: true
            }
            Text {
                text: qsTr("Save changes before closing?")
                color: root.mutedText
                font.pixelSize: 12
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                Item { Layout.fillWidth: true }
                Basic.Button {
                    text: qsTr("Discard")
                    background: Rectangle { radius: 8; color: root.fieldColor; border.color: root.fieldBorder }
                    contentItem: Text { text: qsTr("Discard"); color: root.strongText; font.pixelSize: 12 }
                    onClicked: {
                        confirmCloseVisible = false
                        root.visible = false
                    }
                }
                Basic.Button {
                    text: qsTr("Save")
                    background: Rectangle { radius: 8; color: "#24344f"; border.color: root.fieldBorder }
                    contentItem: Text { text: qsTr("Save"); color: root.strongText; font.pixelSize: 12 }
                    onClicked: {
                        applyChanges()
                        confirmCloseVisible = false
                        root.visible = false
                    }
                }
            }
        }
    }
}
