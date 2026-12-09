cmake_minimum_required(VERSION 3.14)

project(vecto_core
    VERSION 0.1.0
    DESCRIPTION "High-performance vector database built from scratch in C++"
    LANGUAGES CXX
)

# Enforce C++17 globally without compiler-specific extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDE / clangd IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------
# Core Library Target
# ---------------------------------------------------------
add_library(vecto_core_lib STATIC
    src/database.cpp
)

target_include_directories(vecto_core_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Strict compiler warnings for production hygiene
if(MSVC)
    target_compile_options(vecto_core_lib PRIVATE /W4)
else()
    target_compile_options(vecto_core_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---------------------------------------------------------
# Main Executable (CLI Sandbox)
# ---------------------------------------------------------
add_executable(vecto_core_app
    src/main.cpp
)

target_link_libraries(vecto_core_app
    PRIVATE
        vecto_core_lib
)

# ---------------------------------------------------------
# Unit Testing (Google Test via FetchContent)
# ---------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
)
# Prevent Google Test from overriding parent project compiler/linker settings on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(vecto_tests
    tests/test_database.cpp
)

target_link_libraries(vecto_tests
    PRIVATE
        vecto_core_lib
        GTest::gtest_main
)

gtest_discover_tests(vecto_tests)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.0
)
FetchContent_MakeAvailable(googlebenchmark)

add_executable(vecto_benchmarks benchmarks/bench_database.cpp)
target_link_libraries(vecto_benchmarks
    PRIVATE
        vecto_core_lib
        benchmark::benchmark_main
)