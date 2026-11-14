cmake_minimum_required(VERSION 3.20)
project(TerminalGame)

# Set C++ standard to the latest features
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tell CMake where your main source file is
add_executable(TerminalGame src/main.cpp)