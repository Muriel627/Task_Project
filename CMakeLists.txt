cmake_minimum_required(VERSION 3.20)

project(Task_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# biblioteca con logica sin main
add_library(task_lib
    src/Task.cpp
        src/TaskManager.cpp
        src/MenuHandler.cpp
)
target_include_directories(task_lib PUBLIC src/include)
target_compile_options(task_lib PRIVATE -Wall -Wextra -Wpedantic)
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE task_lib)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)

option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
    enable_testing()

    add_executable(tests
    tests/TaskTest.cpp
    tests/TaskManagerTest.cpp
            tests/TaskManagerTest.cpp
    )
    target_link_libraries(tests PRIVATE task_lib GTest::gtest_main)
    target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)

    include(GoogleTest)
    gtest_discover_tests(tests)
endif()


