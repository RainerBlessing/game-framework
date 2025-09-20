# Minimal Game Example CMakeLists.txt

# Define the minimal example target
set(MINIMAL_SOURCES
    main.cpp
    MinimalGame.cpp
)

set(MINIMAL_HEADERS
    MinimalGame.h
)

# Create executable for minimal example
add_executable(minimal_game ${MINIMAL_SOURCES} ${MINIMAL_HEADERS})

# Link with framework and required libraries
target_link_libraries(minimal_game
    framework
    ${SDL2_LIBRARIES}
    ${wxWidgets_LIBRARIES}
)

# Include directories
target_include_directories(minimal_game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/framework
    ${SDL2_INCLUDE_DIRS}
    ${wxWidgets_INCLUDE_DIRS}
)

# Platform-specific settings
if(UNIX)
    target_link_libraries(minimal_game pthread)
    target_compile_definitions(minimal_game PRIVATE
        _LARGE_FILES
        _FILE_OFFSET_BITS=64
        __WXGTK__
    )
endif()

# Set output directory
set_target_properties(minimal_game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/examples/minimal
)

# Install the example
install(TARGETS minimal_game DESTINATION bin/examples)

# Copy any example assets if they exist
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/assets)
    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets/
            DESTINATION bin/examples/minimal_assets)
endif()

# Add the example to the main examples target
if(NOT TARGET examples)
    add_custom_target(examples)
endif()
add_dependencies(examples minimal_game)