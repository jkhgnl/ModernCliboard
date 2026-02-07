import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import Cliboard

Drawer {
    id: drawer
    width: 360
    edge: Qt.RightEdge
    modal: false
    dim: false

    SystemPalette { id: sys }

    Rectangle {
        anchors.fill: parent
        color: sys.window

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 16

            RowLayout {
                spacing: 8
                Image {
                    source: "qrc:/qt/qml/Cliboard/assets/icons/settings-ai.svg"
                    width: 18
                    height: 18
                    fillMode: Image.PreserveAspectFit
                }
                Text {
                    text: I18n.t("settings")
                    color: sys.windowText
                    font.pixelSize: 18
                    font.bold: true
                }
            }

            Rectangle { height: 1; color: sys.mid; Layout.fillWidth: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: I18n.t("history_limit"); color: sys.text; font.pixelSize: 13 }
                SpinBox {
                    from: 50
                    to: 2000
                    stepSize: 50
                    value: settingsManager.historyLimit
                    Layout.fillWidth: true
                    onValueChanged: settingsManager.historyLimit = value
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Text { text: I18n.t("language"); color: sys.text; font.pixelSize: 13 }
                ComboBox {
                    id: languageBox
                    Layout.fillWidth: true
                    model: [I18n.t("lang_zh"), I18n.t("lang_en")]
                    currentIndex: settingsManager.language === "en-US" ? 1 : 0
                    onActivated: settingsManager.language = (currentIndex === 1 ? "en-US" : "zh-CN")
                }
            }

            Switch {
                text: I18n.t("pause_listening")
                checked: settingsManager.pauseListening
                onToggled: settingsManager.pauseListening = checked
            }

            Switch {
                text: I18n.t("enable_autostart")
                checked: settingsManager.autoStartEnabled
                onToggled: settingsManager.autoStartEnabled = checked
            }

            Switch {
                text: I18n.t("case_insensitive")
                checked: settingsManager.regexCaseInsensitive
                onToggled: settingsManager.regexCaseInsensitive = checked
            }

            Switch {
                text: I18n.t("enable_hotkey")
                checked: settingsManager.hotkeyEnabled
                onToggled: settingsManager.hotkeyEnabled = checked
            }

            TextField {
                placeholderText: I18n.t("hotkey_placeholder")
                text: settingsManager.hotkeySequence
                onEditingFinished: settingsManager.hotkeySequence = text.trim()
            }

            Text {
                text: I18n.t("hotkey_hint")
                wrapMode: Text.Wrap
                color: Qt.rgba(sys.text.r, sys.text.g, sys.text.b, 0.6)
                font.pixelSize: 11
            }

            Item { Layout.fillHeight: true }
        }
    }
}
