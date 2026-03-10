cmake_minimum_required(VERSION 3.31)

project(main)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Dependencies
find_package(GTest CONFIG REQUIRED)
find_package(simdjson CONFIG REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable testing
enable_testing()

# Main sources
set(CPP_TEMPLATE_SOURCES
    src/main.cpp
    src/JsonService/JsonService.cpp
)

# Test sources
set(CPP_TEMPLATE_TEST_SOURCES
    src/main_test.cpp
    src/JsonService/JsonService_test.cpp
)

# Main executable
add_executable(main ${CPP_TEMPLATE_SOURCES})

target_compile_options(main PRIVATE
    -O3
    -march=native
)

target_include_directories(main PRIVATE src)

target_link_libraries(main PRIVATE
    simdjson::simdjson
    Qt6::Widgets
)

# Test executable
add_executable(tests
    ${CPP_TEMPLATE_TEST_SOURCES}
    src/JsonService/JsonService.cpp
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
