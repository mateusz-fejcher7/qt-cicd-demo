cmake_minimum_required(VERSION 3.21)

project(QtCicdDemo
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

# The QML module (C++ model + QML files) lives in a static library,
# so the app and the tests can both link it
qt_add_library(todoapp_qml STATIC)

set_source_files_properties(qml/Main.qml PROPERTIES QT_RESOURCE_ALIAS Main.qml)
set_source_files_properties(qml/TodoDelegate.qml PROPERTIES QT_RESOURCE_ALIAS TodoDelegate.qml)

qt_add_qml_module(todoapp_qml
    URI TodoApp
    QML_FILES
        qml/Main.qml
        qml/TodoDelegate.qml
    SOURCES
        src/todomodel.h
        src/todomodel.cpp
)

target_include_directories(todoapp_qml PUBLIC src)

target_link_libraries(todoapp_qml PUBLIC Qt6::Quick)

# The app itself is only main.cpp
qt_add_executable(todoapp
    src/main.cpp
)

# Linking the plugin target pulls in the library and registers the module
target_link_libraries(todoapp PRIVATE Qt6::Quick todoapp_qmlplugin)

set_target_properties(todoapp PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

# ---- Tests ----
# enable_testing() must be in the top-level file, so ctest finds the tests
# from the build folder. The tests themselves live in tests/
enable_testing()
add_subdirectory(tests)
