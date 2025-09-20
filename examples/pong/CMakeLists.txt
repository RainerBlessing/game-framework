# Pong Game Example
cmake_minimum_required(VERSION 3.10)

project(pong_example)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(SDL2 REQUIRED)

# Include directories
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(../../framework)

# Source files
set(PONG_SOURCES
    main.cpp
    PongGame.cpp
)

# Headers
set(PONG_HEADERS
    PongGame.h
)

# Create executable
add_executable(pong_game ${PONG_SOURCES} ${PONG_HEADERS})

# Link libraries
target_link_libraries(pong_game
    framework
    ${SDL2_LIBRARIES}
)

# Set properties
set_target_properties(pong_game PROPERTIES
    OUTPUT_NAME "pong_game"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples/pong"
)

# Installation
install(TARGETS pong_game
    RUNTIME DESTINATION examples/pong
)