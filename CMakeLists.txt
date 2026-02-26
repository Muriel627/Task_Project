cmake_minimum_required(VERSION 4.0)

project(Task_Project)

set(CMAKE_CXX_STANDARD 20)

include_directories(src/include)

add_executable(Task_Project src/main.cpp
        src/include/Task.h
        src/include/TaskManager.h
        src/Task.cpp
        src/TaskManager.cpp)