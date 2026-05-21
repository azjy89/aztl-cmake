cmake_minimum_required(VERSION 3.25)

project(mystl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(mystl_tests
    tests/main.cpp
)

target_include_directories(mystl_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(mystl_tests PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
)