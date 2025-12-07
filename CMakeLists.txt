cmake_minimum_required(VERSION 3.31)
project(main)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Dependencies
find_package(GTest CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(RapidJSON CONFIG REQUIRED)

# Include directories
include_directories(src)

set(CPP_TEMPLATE_SOURCES src/main.cpp)

# Main Executable
add_executable(
  main
  ${CPP_TEMPLATE_SOURCES}
  # Classes
)

target_link_libraries(main PRIVATE  fmt::fmt RapidJSON rapidjson)

# Format Checks
add_custom_target(
  check-format
  COMMAND clang-format --dry-run ${CPP_TEMPLATE_SOURCES}
          ${CPP_TEMPLATE_TEST_SOURCES}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  COMMENT "checking format in src...")

add_custom_target(
  format
  COMMAND clang-format -i ${CPP_TEMPLATE_SOURCES} ${CPP_TEMPLATE_TEST_SOURCES}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  COMMENT "checking format in tests...")


