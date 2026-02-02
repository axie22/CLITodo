cmake_minimum_required(VERSION 3.10)

project(TodoApp VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(todo_cli main.cpp task.cpp)