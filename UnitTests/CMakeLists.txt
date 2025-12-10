cmake_minimum_required(VERSION 3.14)
project(OrderProject)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests
    tests.cpp
    order.cpp
    order.h
)

target_link_libraries(run_tests GTest::gtest_main)