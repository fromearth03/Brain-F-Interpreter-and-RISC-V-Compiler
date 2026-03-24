cmake_minimum_required(VERSION 4.0)
project(BF_interpreter)

set(CMAKE_CXX_STANDARD 20)

add_executable(BF_interpreter main.cpp
        Compiler.hpp
        shared_operation.hpp
        Interpreter.hpp
        Error_Handler.hpp)
