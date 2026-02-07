#include "appcontroller.h"
#include "autostartservice.h"
#include "clipboardmanager.h"
#include "historyfiltermodel.h"
#include "historymodel.h"
#include "historystore.h"
#include "hotkeymanager.h"
#include "settingsmanager.h"
#include "traycontroller.h"

#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTranslator>

namespace {
QString translatorFileFor(const QString &language)
{
    if (language == "en-US") {
        return "Cliboard_en_US.qm";
    }
    return "Cliboard_zh_CN.qm";
}
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setOrganizationName("Jkhgnl");
    app.setApplicationName("ModernCliboard");

    SettingsManager settings;
    HistoryStore store;
    HistoryModel model(&store);
    HistoryFilterModel filterModel;
    filterModel.setSourceModel(&model);
    ClipboardManager clipboard(&store, &model);
    TrayController tray;
    AutoStartService autoStart;
    HotkeyManager hotkey;
    AppController appController;

    QTranslator translator;
    const auto loadTranslator = [&](const QString &language) {
        app.removeTranslator(&translator);
        const bool loaded = translator.load(translatorFileFor(language), QCoreApplication::applicationDirPath());
        Q_UNUSED(loaded);
        app.installTranslator(&translator);
    };

    loadTranslator(settings.language());

    model.setClipboardAccessor(&clipboard);
    clipboard.setHistoryLimit(settings.historyLimit());
    clipboard.setPaused(settings.pauseListening());
    model.enforceLimit(settings.historyLimit());

    filterModel.setCaseInsensitive(settings.regexCaseInsensitive());

    tray.setPaused(settings.pauseListening());
    tray.setTrayIcon(QIcon(":/qt/qml/Cliboard/assets/icons/clipboard-typography.svg"));
    tray.setLanguage(settings.language());
    tray.show();

    QObject::connect(&tray, &TrayController::requestShow, &appController, &AppController::toggleWindow);
    QObject::connect(&tray, &TrayController::requestQuit, &appController, &AppController::quit);
    QObject::connect(&tray, &TrayController::requestTogglePause, &settings, [&settings]() {
        settings.setPauseListening(!settings.pauseListening());
    });
    QObject::connect(&tray, &TrayController::requestSettings, &appController, &AppController::openSettings);

    QObject::connect(&settings, &SettingsManager::historyLimitChanged, &clipboard, [&]() {
        clipboard.setHistoryLimit(settings.historyLimit());
        model.enforceLimit(settings.historyLimit());
    });
    QObject::connect(&settings, &SettingsManager::pauseListeningChanged, &clipboard, [&]() {
        clipboard.setPaused(settings.pauseListening());
    });
    QObject::connect(&settings, &SettingsManager::pauseListeningChanged, &tray, [&]() {
        tray.setPaused(settings.pauseListening());
    });
    QObject::connect(&settings, &SettingsManager::regexCaseInsensitiveChanged, &filterModel, [&]() {
        filterModel.setCaseInsensitive(settings.regexCaseInsensitive());
    });
    QObject::connect(&settings, &SettingsManager::autoStartEnabledChanged, &autoStart, [&]() {
        autoStart.setEnabled(settings.autoStartEnabled());
    });
    QObject::connect(&settings, &SettingsManager::hotkeyEnabledChanged, &hotkey, [&]() {
        hotkey.setEnabled(settings.hotkeyEnabled());
    });
    QObject::connect(&settings, &SettingsManager::hotkeySequenceChanged, &hotkey, [&]() {
        hotkey.setSequence(settings.hotkeySequence());
    });

    QQmlApplicationEngine engine;

    QObject::connect(&settings, &SettingsManager::languageChanged, &app, [&]() {
        loadTranslator(settings.language());
        tray.setLanguage(settings.language());
        engine.retranslate();
    });

    QObject::connect(&hotkey, &HotkeyManager::activated, &appController, &AppController::toggleWindow);

    autoStart.setEnabled(settings.autoStartEnabled());
    hotkey.setEnabled(settings.hotkeyEnabled());
    hotkey.setSequence(settings.hotkeySequence());

    app.installNativeEventFilter(&hotkey);

    engine.rootContext()->setContextProperty("historyModel", &model);
    engine.rootContext()->setContextProperty("historyFilterModel", &filterModel);
    engine.rootContext()->setContextProperty("settingsManager", &settings);
    engine.rootContext()->setContextProperty("clipboardManager", &clipboard);
    engine.rootContext()->setContextProperty("appController", &appController);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("Cliboard", "Main");

    return app.exec();
}
