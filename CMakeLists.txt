cmake_minimum_required(VERSION 3.14)
project(MyGTestProject)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        release-1.12.1
)

FetchContent_MakeAvailable(googletest)

add_executable(my_tests main.cpp
        helperAlgoritmi.cpp
        helperAlgoritmi.h
        helperGenerare.cpp
        helperGenerare.h)

target_link_libraries(my_tests GTest::gtest_main)