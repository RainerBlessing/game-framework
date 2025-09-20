# Framework CMakeLists.txt
# Modular build configuration for the game framework library

cmake_minimum_required(VERSION 3.10)

# Framework project configuration
project(GameFramework VERSION 1.0.0 LANGUAGES CXX)

# Use C++11 standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Framework build options
option(FRAMEWORK_BUILD_SHARED "Build framework as shared library" OFF)
option(FRAMEWORK_BUILD_EXAMPLES "Build framework examples" ON)
option(FRAMEWORK_ENABLE_TESTS "Enable framework unit tests" ON)
option(FRAMEWORK_ENABLE_SDL_IMAGE "Enable SDL_image support for texture loading" ON)

# Platform-specific compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive -Wno-write-strings")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")
endif()

# Find required dependencies
find_package(SDL2 REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS core base html)

# Optional: Find SDL_image
if(FRAMEWORK_ENABLE_SDL_IMAGE)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(SDL2_IMAGE QUIET SDL2_image)
        if(SDL2_IMAGE_FOUND)
            add_definitions(-DHAVE_SDL_IMAGE)
            message(STATUS "SDL_image found - enabling extended image format support")
        else()
            message(STATUS "SDL_image not found - only BMP format will be supported")
        endif()
    endif()
endif()

# Debug output
message(STATUS "Framework - Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Framework - C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Framework - SDL2 Include: ${SDL2_INCLUDE_DIRS}")
message(STATUS "Framework - SDL2 Libraries: ${SDL2_LIBRARIES}")
message(STATUS "Framework - wxWidgets Include: ${wxWidgets_INCLUDE_DIRS}")
message(STATUS "Framework - wxWidgets Libraries: ${wxWidgets_LIBRARIES}")

# Collect framework source files by component
set(FRAMEWORK_CORE_SOURCES
    core/Game.cpp
    core/GameLoop.cpp
    core/Config.cpp
    core/Vector2.cpp
)

set(FRAMEWORK_CORE_HEADERS
    core/IGame.h
    core/IScene.h
    core/Game.h
    core/GameLoop.h
    core/Config.h
    core/Vector2.h
)

set(FRAMEWORK_RENDERING_SOURCES
    rendering/SDL2Renderer.cpp
    rendering/Surface.cpp
)

set(FRAMEWORK_RENDERING_HEADERS
    rendering/IRenderer.h
    rendering/SDL2Renderer.h
    rendering/Surface.h
)

set(FRAMEWORK_INPUT_SOURCES
    input/InputManager.cpp
    input/InputEvent.cpp
    input/KeyMapper.cpp
)

set(FRAMEWORK_INPUT_HEADERS
    input/InputManager.h
    input/InputEvent.h
    input/KeyMapper.h
)

set(FRAMEWORK_SCENE_SOURCES
    scene/SceneManager.cpp
    scene/GameStateManager.cpp
    scene/SceneTransition.cpp
)

set(FRAMEWORK_SCENE_HEADERS
    scene/SceneManager.h
    scene/GameStateManager.h
    scene/SceneTransition.h
)

set(FRAMEWORK_UI_SOURCES
    ui/ApplicationFrame.cpp
    ui/RenderPanel.cpp
    ui/MenuActionHandler.cpp
)

set(FRAMEWORK_UI_HEADERS
    ui/ApplicationFrame.h
    ui/RenderPanel.h
    ui/MenuActionHandler.h
)

set(FRAMEWORK_ASSETS_SOURCES
    assets/AssetManager.cpp
    assets/TextureLoader.cpp
)

set(FRAMEWORK_ASSETS_HEADERS
    assets/AssetManager.h
    assets/TextureLoader.h
)

# Combine all sources
set(FRAMEWORK_SOURCES
    ${FRAMEWORK_CORE_SOURCES}
    ${FRAMEWORK_RENDERING_SOURCES}
    ${FRAMEWORK_INPUT_SOURCES}
    ${FRAMEWORK_SCENE_SOURCES}
    ${FRAMEWORK_UI_SOURCES}
    ${FRAMEWORK_ASSETS_SOURCES}
)

set(FRAMEWORK_HEADERS
    ${FRAMEWORK_CORE_HEADERS}
    ${FRAMEWORK_RENDERING_HEADERS}
    ${FRAMEWORK_INPUT_HEADERS}
    ${FRAMEWORK_SCENE_HEADERS}
    ${FRAMEWORK_UI_HEADERS}
    ${FRAMEWORK_ASSETS_HEADERS}
)

# Create framework library target
if(FRAMEWORK_BUILD_SHARED)
    add_library(framework SHARED ${FRAMEWORK_SOURCES} ${FRAMEWORK_HEADERS})
    target_compile_definitions(framework PRIVATE FRAMEWORK_BUILD_SHARED)
    message(STATUS "Framework - Building as shared library")
else()
    add_library(framework STATIC ${FRAMEWORK_SOURCES} ${FRAMEWORK_HEADERS})
    message(STATUS "Framework - Building as static library")
endif()

# Framework include directories
target_include_directories(framework PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
    $<INSTALL_INTERFACE:include>
    ${SDL2_INCLUDE_DIRS}
    ${wxWidgets_INCLUDE_DIRS}
)

# Framework link libraries
target_link_libraries(framework PUBLIC
    ${SDL2_LIBRARIES}
    ${wxWidgets_LIBRARIES}
)

# Link SDL_image if available
if(SDL2_IMAGE_FOUND)
    target_include_directories(framework PRIVATE ${SDL2_IMAGE_INCLUDE_DIRS})
    target_link_libraries(framework PRIVATE ${SDL2_IMAGE_LIBRARIES})
endif()

# Platform-specific libraries
if(UNIX)
    target_link_libraries(framework PUBLIC pthread)

    # Platform-specific definitions
    target_compile_definitions(framework PUBLIC
        _LARGE_FILES
        _FILE_OFFSET_BITS=64
        __WXGTK__
    )
endif()

if(WIN32)
    target_compile_definitions(framework PUBLIC
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
endif()

# Framework compile definitions
target_compile_definitions(framework PUBLIC
    FRAMEWORK_VERSION_MAJOR=1
    FRAMEWORK_VERSION_MINOR=0
    FRAMEWORK_VERSION_PATCH=0
)

# Set target properties
set_target_properties(framework PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    OUTPUT_NAME "gameframework"
    EXPORT_NAME Framework
)

# Create framework alias for consistent naming
add_library(GameFramework::Framework ALIAS framework)

# Install configuration
include(GNUInstallDirs)

# Install framework library
install(TARGETS framework
    EXPORT GameFrameworkTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Install framework headers
install(FILES ${FRAMEWORK_CORE_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/core
)

install(FILES ${FRAMEWORK_RENDERING_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/rendering
)

install(FILES ${FRAMEWORK_INPUT_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/input
)

install(FILES ${FRAMEWORK_SCENE_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/scene
)

install(FILES ${FRAMEWORK_UI_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/ui
)

install(FILES ${FRAMEWORK_ASSETS_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/framework/assets
)

# Export framework targets
install(EXPORT GameFrameworkTargets
    FILE GameFrameworkTargets.cmake
    NAMESPACE GameFramework::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GameFramework
)

# Create framework config files
include(CMakePackageConfigHelpers)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/GameFrameworkConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/GameFrameworkConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GameFramework
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/GameFrameworkConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/GameFrameworkConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/GameFrameworkConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GameFramework
)

# Export targets for build tree
export(EXPORT GameFrameworkTargets
    FILE "${CMAKE_CURRENT_BINARY_DIR}/GameFrameworkTargets.cmake"
    NAMESPACE GameFramework::
)

# Register package in user package registry
export(PACKAGE GameFramework)

# Summary
message(STATUS "Framework configuration summary:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Library type: ${FRAMEWORK_BUILD_SHARED}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  SDL_image support: ${SDL2_IMAGE_FOUND}")