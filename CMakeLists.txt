cmake_minimum_required(VERSION 3.15)
project(TaskFlow CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(taskflow taskflow.cpp)
target_link_libraries(taskflow PRIVATE raylib)

if(WIN32)
    target_link_libraries(taskflow PRIVATE opengl32 gdi32 winmm)
endif()
