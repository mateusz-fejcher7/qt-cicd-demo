find_package(Qt6 REQUIRED COMPONENTS Test QuickTest)

# ---- Smoke test: does the app start at all? ----
# Start the app headless for 8 s.
# Exit 124 = timeout killed it = still running = pass.
# Exit 255 = QML failed to load (exit(-1) in main.cpp) = fail.
add_test(NAME smoke
    COMMAND sh -c "timeout 8 \"$0\"; test $? -eq 124" $<TARGET_FILE:todoapp>
)

# ---- C++ unit test for TodoModel (Qt Test) ----
qt_add_executable(tst_todomodel tst_todomodel.cpp)
target_link_libraries(tst_todomodel PRIVATE Qt6::Test todoapp_qml)
add_test(NAME tst_todomodel COMMAND tst_todomodel)

# ---- QML tests (Qt Quick Test) ----
# Runs every tests/qml/tst_*.qml file. The TodoApp module comes from
# the linked plugin, so "import TodoApp" works without an import path.
qt_add_executable(tst_qml tst_qml.cpp)
target_link_libraries(tst_qml PRIVATE Qt6::QuickTest todoapp_qmlplugin)
target_compile_definitions(tst_qml PRIVATE
    QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/qml"
)
add_test(NAME tst_qml COMMAND tst_qml)

set_tests_properties(smoke tst_todomodel tst_qml PROPERTIES
    ENVIRONMENT QT_QPA_PLATFORM=offscreen
)
