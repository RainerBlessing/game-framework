# Examples CMakeLists.txt
# Build configuration for framework examples

cmake_minimum_required(VERSION 3.10)

# Check if this is a standalone build or part of main project
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    # Standalone build
    project(FrameworkExamples)
    message(STATUS "Building examples standalone...")

    # Find the framework (assumes it's installed or built nearby)
    set(FRAMEWORK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../framework")
    if(EXISTS "${FRAMEWORK_DIR}/CMakeLists.txt")
        add_subdirectory("${FRAMEWORK_DIR}" framework_build)
        message(STATUS "Found framework in: ${FRAMEWORK_DIR}")
    else()
        message(FATAL_ERROR "Framework not found. Please build the main project first or ensure framework is available.")
    endif()

    # Find required packages for standalone build
    find_package(SDL2 REQUIRED)
    find_package(wxWidgets REQUIRED COMPONENTS core base html)
else()
    # Part of main project
    message(STATUS "Configuring framework examples...")

    # Examples require the framework to be built first
    if(NOT TARGET framework)
        message(FATAL_ERROR "Framework target not found. Examples require the framework to be built.")
    endif()
endif()

# Global examples configuration
option(BUILD_MINIMAL_EXAMPLE "Build minimal example" ON)
option(BUILD_PONG_EXAMPLE "Build Pong example" ON)
option(BUILD_SNAKE_EXAMPLE "Build Snake example" ON)

# Create examples target for building all examples
add_custom_target(examples)

# Add minimal example
if(BUILD_MINIMAL_EXAMPLE)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/minimal/CMakeLists.txt)
        add_subdirectory(minimal)
        message(STATUS "  + Minimal example")
    else()
        message(STATUS "  - Minimal example (not found)")
    endif()
endif()

# Add Pong example
if(BUILD_PONG_EXAMPLE)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/pong/CMakeLists.txt)
        add_subdirectory(pong)
        message(STATUS "  + Pong example")
    else()
        message(STATUS "  - Pong example (not implemented yet)")
    endif()
endif()

# Add Snake example
if(BUILD_SNAKE_EXAMPLE)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/snake/CMakeLists.txt)
        add_subdirectory(snake)
        message(STATUS "  + Snake example")
    else()
        message(STATUS "  - Snake example (not implemented yet)")
    endif()
endif()

# Install examples documentation
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/README.md
        DESTINATION share/examples
        OPTIONAL)

message(STATUS "Examples configuration complete")