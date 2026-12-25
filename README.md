# TaskFlow Pro - Personal Task and Project Management System
Personal Task and Project Management System (first semester C++ project).
![TaskFlow Pro Screenshot](taskflow.jpg)
## Features
- Add, edit and delete tasks
- Mark tasks as completed
- Work and Personal categories
- Filter by status and category
- Total, completed, pending and progress cards
- Tasks are saved in `taskflow_data.txt`

## Concepts used
Functions, if-else, for and while loops, arrays, pointers, file handling.

## Library
raylib (graphical user interface)

## Build and run (MSYS2 UCRT64)

With g++:

    g++ taskflow.cpp -o taskflow.exe -lraylib -lopengl32 -lgdi32 -lwinmm
    ./taskflow.exe

With CMake:

    cmake -S . -B build -G Ninja
    cmake --build build
    ./build/taskflow.exe

## Files
- `taskflow.cpp` - source code
- `CMakeLists.txt` - build settings
- `README.md` - project description
