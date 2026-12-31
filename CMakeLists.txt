cmake_minimum_required(VERSION 3.20)

project(morning VERSION 1.0.0 LANGUAGES CXX)

add_executable(morning src/cli.cpp)
add_executable(vibe src/memory.cpp)
add_executable(tools src/tools.cpp)

target_include_directories(morning include/orchestrator)
target_include_directories(vibe include/memory)
target_include_directories(tools include/tools)

