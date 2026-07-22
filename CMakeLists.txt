cmake_minimum_required(VERSION 3.20)

project(Minishell)

add_executable(Minishell src/shell.cpp src/main.cpp src/parser.cpp src/executor.cpp)  


target_include_directories(Minishell PRIVATE
    include
)