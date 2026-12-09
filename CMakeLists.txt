cmake_minimum_required(VERSION 3.20)
project(DynamicArrayLab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_library(dynamic_array INTERFACE)
target_include_directories(dynamic_array INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(tests
    tests/test_constructors.cpp
    tests/test_destructors.cpp
    tests/test_copy_swap.cpp
    tests/test_move.cpp
    tests/test_insert_remove.cpp
    tests/test_iterator.cpp
    tests/test_const_iterator.cpp
)

target_link_libraries(tests
    PRIVATE
        dynamic_array
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)