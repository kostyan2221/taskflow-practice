cmake_minimum_required(VERSION 3.16)
project(TaskFlow LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic -Werror)
include_directories(include)

add_library(taskflow_core
    src/manager.cpp
    src/validator.cpp
    src/storage.cpp
    src/events.cpp
    src/logger.cpp
    src/cli.cpp
)
add_executable(taskflow_cli main.cpp)
target_link_libraries(taskflow_cli PRIVATE taskflow_core)
