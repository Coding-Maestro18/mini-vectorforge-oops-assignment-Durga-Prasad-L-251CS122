cmake_minimum_required(VERSION 3.14)
project(MiniVectorForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The CLI program
add_library(vectorforge_core
        src/distance.cpp
        src/flat_index.cpp
        src/wal.cpp
        src/engine.cpp
        src//main.cpp
)
target_include_directories(vectorforge_core PUBLIC include)

add_executable(vectorforge src/main.cpp
        src/flat_index.cpp
        src/wal.cpp
        src/engine.cpp
)
target_link_libraries(vectorforge PRIVATE vectorforge_core)

# GoogleTest (downloaded automatically)
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# The tests program
enable_testing()
add_executable(vectorforge_tests
        tests/sanity_test.cpp
        tests/test_distance.cpp
)
target_link_libraries(vectorforge_tests PRIVATE vectorforge_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(vectorforge_tests)
