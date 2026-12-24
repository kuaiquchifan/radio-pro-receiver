cmake_minimum_required(VERSION 3.16)

project(test1 VERSION 0.1 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick Multimedia LinguistTools Sql)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(RadioDemoApp
    main.cpp
    cpp/controllers/RadioController.cpp
    cpp/controllers/RadioController.h
    cpp/models/ChannelModel.cpp
    cpp/models/ChannelModel.h
)

target_include_directories(RadioDemoApp PRIVATE
    cpp/controllers
    cpp/models
)

qt_add_qml_module(RadioDemoApp
    URI RadioDemo.Backend
    VERSION 1.0
    QML_FILES
        Main.qml
        qml/pages/HomePage.qml
        qml/pages/RadioPage.qml
        qml/pages/ChannelsPage.qml
        qml/pages/SettingsPage.qml
        qml/components/RadioDisplay.qml
        qml/components/StatusBar.qml
        qml/components/ChannelButton.qml
        qml/components/PowerButton.qml
        qml/components/PttButton.qml
        qml/components/StyledToolButton.qml
        qml/components/ScanButton.qml
)

qt_add_resources(RadioDemoApp "audio"
    PREFIX "/sounds"
    BASE "sounds"
    FILES sounds/key-click.wav
)

qt_add_translations(RadioDemoApp
    TS_FILES
        translations/radiodemo_en.ts
    RESOURCE_PREFIX "/translations"
)
set_target_properties(RadioDemoApp PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(RadioDemoApp
    PRIVATE 
    Qt6::Quick
    Qt6::Multimedia
    Qt6::Sql
)

include(GNUInstallDirs)
install(TARGETS RadioDemoApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
