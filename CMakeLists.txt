cmake_minimum_required(VERSION 3.20)

project(morning VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SDK "Build C++ SDK" ON)
option(BUILD_SAMPLE_TOOLS "Build sample tools" OFF)

if(BUILD_SDK)
    add_subdirectory(sdk/cpp)
endif()

add_executable(morning src/cli.cpp)
add_executable(vibe src/memory.cpp)
add_executable(tools src/tools.cpp)

target_include_directories(morning 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/include
)
target_include_directories(vibe 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/include
)
target_include_directories(tools 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/include
)

if(BUILD_SDK)
    target_link_libraries(morning PRIVATE Morning::SDK)
endif()

if(BUILD_SAMPLE_TOOLS)
    add_subdirectory(samples/tools)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "build type: ${CMAKE_BUILD_TYPE}")
    add_compile_definitions(DEBUG)
endif()

find_package(Boost REQUIRED)

target_link_libraries(vibe PRIVATE Boost::headers)
