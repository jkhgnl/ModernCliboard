cmake_minimum_required(VERSION 3.16)

project(Cliboard VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Widgets LinguistTools)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appCliboard
    src/main.cpp
    src/appcontroller.cpp
    src/autostartservice.cpp
    src/clipboardmanager.cpp
    src/historyfiltermodel.cpp
    src/historymodel.cpp
    src/historystore.cpp
    src/hotkeymanager.cpp
    src/settingsmanager.cpp
    src/traycontroller.cpp
)

qt_add_qml_module(appCliboard
    URI Cliboard
    QML_FILES
        qml/Main.qml
        qml/SettingsWindow.qml
        qml/components/SearchBar.qml
        qml/components/HistoryItem.qml
        qml/components/TagEditor.qml
    RESOURCES
        assets/icons/clipboard-typography.svg
        assets/icons/location-search.svg
        assets/icons/copy.svg
        assets/icons/trash.svg
        assets/icons/gear.svg
        assets/icons/gear-white.svg
        assets/icons/tag-plus.svg
        assets/icons/settings-ai.svg
)

qt_add_lrelease(appCliboard
    TS_FILES
        translations/Cliboard_zh_CN.ts
        translations/Cliboard_en_US.ts
    QM_FILES_OUTPUT_VARIABLE qm_files
)

add_custom_command(TARGET appCliboard POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:appCliboard>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${qm_files} $<TARGET_FILE_DIR:appCliboard>
)

target_include_directories(appCliboard PRIVATE src)

set_target_properties(appCliboard PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appCliboard
    PRIVATE Qt6::Quick Qt6::QuickControls2 Qt6::Widgets
)

include(GNUInstallDirs)
install(TARGETS appCliboard
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
