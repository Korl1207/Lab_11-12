cmake_minimum_required(VERSION 3.10)

project(Labs11And12)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab11 lab11.cpp)
add_executable(lab12 lab12.cpp)

if (MSVC)
    target_compile_options(lab11 PRIVATE /utf-8)
endif()
