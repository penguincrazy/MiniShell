cmake_minimum_required(VERSION 3.20)

project(MiniShell)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(minishell src/shell.cpp src/main.cpp src/parser.cpp src/executor.cpp)  


target_include_directories(minishell PRIVATE
    include
)