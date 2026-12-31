add_library(morning-sdk STATIC src/sdk.cpp)

add_library(Morning::SDK ALIAS morning-sdk)

target_include_directories(morning-sdk 
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
