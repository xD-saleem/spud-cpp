cmake_minimum_required(VERSION 3.16)

project(main LANGUAGES CXX)

# Standard setup for Qt 6.5+ (Handles the /qt/qml/ prefix automatically)
set(QT_STANDARD_PROJECT_SETUP ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)

# C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Dependencies
find_package(GTest CONFIG REQUIRED)
find_package(simdjson CONFIG REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Quick Widgets Core Gui Qml Concurrent)

# qt_policy(SET QTP0001 NEW)
# qt_policy(SET QTP0004 NEW)
if(COMMAND qt_policy)
    qt_policy(SET QTP0001 NEW)
endif()

# Enable testing
enable_testing()

# Main sources
set(CPP_TEMPLATE_SOURCES
    src/main.cpp
    src/JsonHandler/JsonHandler.hpp
    src/JsonHandler/JsonHandler.cpp
    src/JsonHandler/JsonModel.cpp
    src/JsonHandler/JsonModel.hpp

    src/Parser/JsonParserEngine.cpp
    src/Parser/JsonParserEngine.hpp
)

# Test sources
set(CPP_TEMPLATE_TEST_SOURCES
    src/main_test.cpp
    src/Parser/JsonParserEngine.cpp
    src/Parser/JsonParserEngine.hpp
    src/Parser/JsonParserEngine_test.cpp
)

# Use qt_add_executable for the main app
qt_add_executable(main
    ${CPP_TEMPLATE_SOURCES}
)

qt_add_qml_module(main
    URI MainModule
    VERSION 1.0
    QML_FILES
        src/Main.qml
)

target_compile_options(main PRIVATE
    -O3
    -march=native
    -Wall
    -Wextra
)

target_include_directories(main PRIVATE src)

target_link_libraries(main PRIVATE
    simdjson::simdjson
    Qt6::Quick
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Concurrent
)


# Test executable
add_executable(tests
    ${CPP_TEMPLATE_TEST_SOURCES}
    src/Parser/JsonParserEngine.cpp
)

target_include_directories(tests PRIVATE src)

target_link_libraries(tests PRIVATE
    simdjson::simdjson
    Qt6::Widgets
    GTest::gtest
    GTest::gmock
    GTest::gtest_main
)

# Register tests
add_test(NAME run_tests COMMAND tests)

# Format Checks
add_custom_target(
    check-format
    COMMAND clang-format --dry-run --Werror
        ${CPP_TEMPLATE_SOURCES}
        ${CPP_TEMPLATE_TEST_SOURCES}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Checking format in src..."
)

# target_compile_options(main PRIVATE -fsanitize=address -fno-omit-frame-pointer)
# target_link_options(main PRIVATE -fsanitize=address)
