cmake_minimum_required(VERSION 3.10)
project(GameFrameworkTemplate VERSION 0.7.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use C++11 standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build type configuration (Debug/Release)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the build type: Debug or Release" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release)

# Compiler flags based on build type
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive -Wno-write-strings")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Flags: ${CMAKE_CXX_FLAGS}")
message(STATUS "C++ Debug Flags: ${CMAKE_CXX_FLAGS_DEBUG}")
message(STATUS "C++ Release Flags: ${CMAKE_CXX_FLAGS_RELEASE}")

# Find required packages
find_package(SDL2 REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS core base html)

# Debug output
message(STATUS "SDL2 Include dirs: ${SDL2_INCLUDE_DIRS}")
message(STATUS "SDL2 Libraries: ${SDL2_LIBRARIES}")
message(STATUS "wxWidgets Include dirs: ${wxWidgets_INCLUDE_DIRS}")
message(STATUS "wxWidgets Libraries: ${wxWidgets_LIBRARIES}")
message(STATUS "Build directory: ${CMAKE_BINARY_DIR}")

# Include directories
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${wxWidgets_INCLUDE_DIRS})

# Add wxWidgets definitions and flags
include(${wxWidgets_USE_FILE})

# Framework configuration options
option(FRAMEWORK_BUILD_SHARED "Build framework as shared library" OFF)

# Build framework subdirectory
add_subdirectory(framework)
message(STATUS "Using framework subdirectory build")

# On Unix-like systems (Linux, macOS), we may need to link with additional libraries
if(UNIX)
    # Additional compiler definitions for Unix (applied to framework in its CMakeLists.txt)
endif()

# Framework version definitions
target_compile_definitions(framework PUBLIC
    FRAMEWORK_VERSION="0.7.0"
)

# Add examples subdirectory (optional)
option(BUILD_EXAMPLES "Build framework examples" ON)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
    message(STATUS "Building examples")
endif()

# Git Archive functionality (for template distribution)
find_package(Git)
if(GIT_FOUND)
    # Git Version Information
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        OUTPUT_VARIABLE GIT_COMMIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    # Git Branch Information
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --abbrev-ref HEAD
        OUTPUT_VARIABLE GIT_BRANCH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    # Add version info to framework
    target_compile_definitions(framework PUBLIC
        GIT_COMMIT_HASH="${GIT_COMMIT_HASH}"
        GIT_BRANCH="${GIT_BRANCH}"
    )

    # Git Archive Target for template distribution
    add_custom_target(git-archive
        COMMAND ${CMAKE_COMMAND} -E echo "Creating template archive..."
        COMMAND ${GIT_EXECUTABLE} archive --format=zip --output=${CMAKE_BINARY_DIR}/game-framework-template-${PROJECT_VERSION}.zip HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Creating ZIP archive of game framework template"
    )

    # Git Archive with version prefix
    add_custom_target(git-archive-tagged
        COMMAND ${CMAKE_COMMAND} -E echo "Creating archive with version prefix..."
        COMMAND ${GIT_EXECUTABLE} archive --format=zip --prefix=game-framework-template-${PROJECT_VERSION}/ --output=${CMAKE_BINARY_DIR}/game-framework-template-${PROJECT_VERSION}.zip HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Creating ZIP archive with version prefix"
    )
endif()

# Option for Unit Tests
option(BUILD_TESTS "Build the unit tests" ON)

if(BUILD_TESTS)
    # Collect all test sources
    file(GLOB TEST_SOURCES
        "tests/framework/*.cpp"
        "tests/examples/*.cpp"
    )

    # Add example sources for integration tests
    file(GLOB EXAMPLE_SOURCES
        "examples/minimal/*.cpp"
        "examples/pong/*.cpp"
        "examples/snake/*.cpp"
    )

    # Remove main.cpp files from examples (they have their own main functions)
    list(FILTER EXAMPLE_SOURCES EXCLUDE REGEX ".*/main\\.cpp$")

    # Check if we actually found test sources
    if(TEST_SOURCES)
        # GoogleTest via FetchContent
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG release-1.12.1
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)

        # Create test executable
        add_executable(unit_tests ${TEST_SOURCES} ${EXAMPLE_SOURCES})
        target_link_libraries(unit_tests gtest gtest_main framework)

        # Include paths for tests
        target_include_directories(unit_tests PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/framework
            ${CMAKE_CURRENT_SOURCE_DIR}/examples
            ${SDL2_INCLUDE_DIRS}
            ${wxWidgets_INCLUDE_DIRS}
        )

        # GTest integration
        include(GoogleTest)
        gtest_discover_tests(unit_tests)

        # Convenient test target
        add_custom_target(test
            COMMAND unit_tests
            DEPENDS unit_tests
        )
    else()
        message(WARNING "BUILD_TESTS is enabled, but no test files exist in tests/")
    endif()
endif()

# Find clang-format
find_program(CLANG_FORMAT_EXECUTABLE NAMES clang-format)

if(CLANG_FORMAT_EXECUTABLE)
    file(GLOB_RECURSE ALL_SOURCE_FILES
        ${CMAKE_SOURCE_DIR}/framework/*.cpp
        ${CMAKE_SOURCE_DIR}/framework/*.h
        ${CMAKE_SOURCE_DIR}/examples/*.cpp
        ${CMAKE_SOURCE_DIR}/examples/*.h
    )

    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXECUTABLE} -i ${ALL_SOURCE_FILES}
        COMMENT "Formatting source files with clang-format"
    )
else()
    message(WARNING "clang-format not found. Code formatting will not be available.")
endif()