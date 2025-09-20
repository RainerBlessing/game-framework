# Snake Example CMakeLists.txt
cmake_minimum_required(VERSION 3.10)

# Snake Game Example Configuration
set(SNAKE_SOURCES
    main.cpp
    SnakeGame.cpp
)

set(SNAKE_HEADERS
    SnakeGame.h
)

# Create snake game executable
add_executable(snake_game ${SNAKE_SOURCES} ${SNAKE_HEADERS})

# Link with framework
target_link_libraries(snake_game framework)

# Set output properties
set_target_properties(snake_game PROPERTIES
    OUTPUT_NAME "snake_game"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples/snake"
)

# Include framework headers
target_include_directories(snake_game PRIVATE
    ../../framework
    ../../framework/core
    ../../framework/rendering
    ../../framework/input
    ../../framework/ui
    ../../framework/assets
)

# Copy example assets if any exist
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    file(GLOB_RECURSE SNAKE_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
    if(SNAKE_ASSETS)
        # Copy assets to build directory
        foreach(asset ${SNAKE_ASSETS})
            get_filename_component(asset_name ${asset} NAME)
            configure_file(${asset} "${CMAKE_BINARY_DIR}/examples/snake/assets/${asset_name}" COPYONLY)
        endforeach()
    endif()
endif()

# Add to examples target
if(TARGET examples)
    add_dependencies(examples snake_game)
endif()

# Install snake example
install(TARGETS snake_game
        DESTINATION bin/examples
        COMPONENT examples)

if(SNAKE_ASSETS)
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            DESTINATION share/examples/snake
            COMPONENT examples)
endif()

message(STATUS "Snake example configured")