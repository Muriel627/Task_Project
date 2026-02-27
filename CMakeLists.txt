cmake_minimum_required(VERSION 4.0)

project(Task_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Task.cpp
    src/TaskManager.cpp
    src/MenuHandler.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE src/include)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wpedantic -Werror
)
