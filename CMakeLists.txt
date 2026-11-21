cmake_minimum_required(VERSION 3.20)
project(TerminalGame)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Define your executable and its source files
add_executable(TerminalGame src/main.cpp "src/Random.h" "src/Tutorial.cpp" "src/Tutorial.h" "src/Shop.cpp" "src/Shop.h" "src/Player.cpp" "src/Player.h" "src/InputValidation.h" "src/InputValidation.cpp" "src/Item.cpp" "src/Item.h")

# 2. Hook up your precompiled header
target_precompile_headers(TerminalGame PRIVATE src/pch.h)