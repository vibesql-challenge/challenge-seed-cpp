cmake_minimum_required(VERSION 3.16)
project(sql-challenge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Main executable
add_executable(sql-challenge src/main.cpp)

# Release optimizations
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(sql-challenge PRIVATE -O3 -DNDEBUG)
endif()

# Custom targets
add_custom_target(test
    COMMAND ${CMAKE_SOURCE_DIR}/scripts/run_tests.py
    DEPENDS sql-challenge
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running SQLLogicTest suite"
)

add_custom_target(conformance
    COMMAND ${CMAKE_SOURCE_DIR}/scripts/run_tests.py --summary
    DEPENDS sql-challenge
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Checking conformance"
)
