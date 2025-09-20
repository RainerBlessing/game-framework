#!/bin/bash

# create_template.sh - Generate new projects from the game framework template
#
# This script creates a new game project based on the framework template,
# copying necessary files and setting up the build system.

set -e  # Exit on any error

# Script configuration
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TEMPLATE_DIR="$(dirname "$SCRIPT_DIR")"
DEFAULT_PROJECT_NAME="MyGame"
DEFAULT_OUTPUT_DIR="."

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Logging functions
log_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

log_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

log_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Usage information
usage() {
    cat << EOF
Usage: $0 [OPTIONS] <project_name> [output_directory]

Generate a new game project from the framework template.

Arguments:
    project_name      Name of the new project (default: $DEFAULT_PROJECT_NAME)
    output_directory  Directory to create project in (default: $DEFAULT_OUTPUT_DIR)

Options:
    -h, --help        Show this help message
    -v, --verbose     Enable verbose output
    -f, --force       Force overwrite existing directory
    --minimal         Create minimal project (framework + basic main only)
    --example TYPE    Include example project (minimal, pong)
    --git-init        Initialize git repository in new project
    --check-deps      Check for required dependencies

Examples:
    $0 MyAwesomeGame ~/projects/
    $0 --minimal SimpleGame
    $0 --example pong PongClone ~/games/
    $0 --check-deps

Dependencies:
    - cmake (>= 3.10)
    - SDL2 development libraries
    - wxWidgets development libraries
    - git (optional, for --git-init)
EOF
}

# Dependency checking
check_dependencies() {
    log_info "Checking dependencies..."

    local missing_deps=()

    # Check CMake
    if ! command -v cmake &> /dev/null; then
        missing_deps+=("cmake")
    else
        local cmake_version=$(cmake --version | head -n1 | sed 's/cmake version //')
        log_info "Found CMake: $cmake_version"
    fi

    # Check pkg-config for library detection
    if ! command -v pkg-config &> /dev/null; then
        missing_deps+=("pkg-config")
    fi

    # Check SDL2
    if ! pkg-config --exists sdl2 2>/dev/null; then
        missing_deps+=("libsdl2-dev / SDL2-devel")
    else
        local sdl2_version=$(pkg-config --modversion sdl2)
        log_info "Found SDL2: $sdl2_version"
    fi

    # Check wxWidgets
    if ! command -v wx-config &> /dev/null; then
        missing_deps+=("libwxgtk3.0-dev / wxGTK3-devel")
    else
        local wx_version=$(wx-config --version 2>/dev/null || echo "unknown")
        log_info "Found wxWidgets: $wx_version"
    fi

    # Check Git (optional)
    if command -v git &> /dev/null; then
        local git_version=$(git --version | cut -d' ' -f3)
        log_info "Found Git: $git_version"
    fi

    if [ ${#missing_deps[@]} -gt 0 ]; then
        log_error "Missing dependencies:"
        for dep in "${missing_deps[@]}"; do
            echo "  - $dep"
        done
        echo
        echo "Install commands for common distributions:"
        echo "  Ubuntu/Debian: sudo apt-get install cmake pkg-config libsdl2-dev libwxgtk3.0-dev"
        echo "  Fedora/RHEL:   sudo dnf install cmake pkgconf SDL2-devel wxGTK3-devel"
        echo "  Arch Linux:    sudo pacman -S cmake pkgconf sdl2 wxgtk3"
        echo "  macOS:         brew install cmake sdl2 wxwidgets"
        return 1
    fi

    log_success "All dependencies are available!"
    return 0
}

# Project template creation
create_project_structure() {
    local project_name="$1"
    local project_dir="$2"
    local include_examples="$3"
    local example_type="$4"

    log_info "Creating project structure for '$project_name'..."

    # Create main directories
    mkdir -p "$project_dir"/{src,assets,docs}

    if [ "$include_examples" = "true" ]; then
        mkdir -p "$project_dir/examples"
    fi

    # Copy framework
    log_info "Copying framework..."
    cp -r "$TEMPLATE_DIR/framework" "$project_dir/"

    # Create main CMakeLists.txt
    log_info "Generating CMakeLists.txt..."
    cat > "$project_dir/CMakeLists.txt" << EOF
cmake_minimum_required(VERSION 3.10)
project($project_name VERSION 1.0.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use C++11 standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build type configuration
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the build type: Debug or Release" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release)

# Compiler flags
set(CMAKE_CXX_FLAGS "\${CMAKE_CXX_FLAGS} -fpermissive -Wno-write-strings")
set(CMAKE_CXX_FLAGS_DEBUG "\${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "\${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

message(STATUS "Build Type: \${CMAKE_BUILD_TYPE}")

# Find required packages
find_package(SDL2 REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS core base html)

# Add framework subdirectory
add_subdirectory(framework)

# Application source files
file(GLOB SOURCES "src/*.cpp")
file(GLOB HEADERS "src/*.h")

# Create executable
add_executable($project_name \${SOURCES} \${HEADERS})

# Link with framework and libraries
target_link_libraries($project_name framework \${SDL2_LIBRARIES} \${wxWidgets_LIBRARIES})
target_include_directories($project_name PRIVATE \${CMAKE_CURRENT_SOURCE_DIR}/framework)

# Platform-specific settings
if(UNIX)
    target_link_libraries($project_name pthread)
    target_compile_definitions($project_name PRIVATE
        _LARGE_FILES
        _FILE_OFFSET_BITS=64
        __WXGTK__
    )
endif()

# Install configuration
install(TARGETS $project_name DESTINATION bin)
EOF

    # Create basic main.cpp
    log_info "Creating main application file..."
    if [ "$example_type" = "minimal" ]; then
        create_minimal_main "$project_dir" "$project_name"
    elif [ "$example_type" = "pong" ]; then
        create_pong_example "$project_dir" "$project_name"
    else
        create_basic_main "$project_dir" "$project_name"
    fi

    # Create README
    log_info "Creating documentation..."
    cat > "$project_dir/README.md" << EOF
# $project_name

A game project built with the Game Framework.

## Building

### Prerequisites

- CMake 3.10 or higher
- SDL2 development libraries
- wxWidgets development libraries
- C++11 compatible compiler

### Build Instructions

\`\`\`bash
mkdir build
cd build
cmake ..
make
\`\`\`

### Running

\`\`\`bash
./$project_name
\`\`\`

## Project Structure

- \`src/\` - Application source code
- \`framework/\` - Game framework library
- \`assets/\` - Game assets (textures, sounds, etc.)
- \`docs/\` - Documentation

## Framework Features

- SDL2 rendering with hardware acceleration
- wxWidgets UI integration
- Scene management system
- Input handling (keyboard, mouse, controllers)
- Asset management with caching
- Configuration system
- Cross-platform support

## License

[Specify your license here]
EOF

    # Create .gitignore
    cat > "$project_dir/.gitignore" << 'EOF'
# Build directories
build/
cmake-build-*/

# IDE files
.vscode/
.idea/
*.swp
*.swo

# OS files
.DS_Store
Thumbs.db

# Compiled binaries
*.exe
*.so
*.dylib
*.a

# CMake generated files
CMakeCache.txt
CMakeFiles/
Makefile
cmake_install.cmake
CTestTestfile.cmake
compile_commands.json
EOF
}

# Create basic main application
create_basic_main() {
    local project_dir="$1"
    local project_name="$2"

    cat > "$project_dir/src/main.cpp" << EOF
#include <iostream>
#include "framework/core/Game.h"

class ${project_name}Game : public framework::Game {
public:
    ${project_name}Game() : framework::Game(createConfig()) {}

protected:
    bool onInitialize() override {
        std::cout << "Initializing $project_name..." << std::endl;
        return true;
    }

    void onUpdate(float deltaTime) override {
        // Update game logic here
    }

    void onRender() override {
        // Custom rendering here
        if (getRenderer()) {
            getRenderer()->clear(framework::Color::Blue());
        }
    }

    void onCleanup() override {
        std::cout << "Shutting down $project_name..." << std::endl;
    }

private:
    framework::GameConfig createConfig() {
        framework::GameConfig config;
        config.title = "$project_name";
        config.windowWidth = 800;
        config.windowHeight = 600;
        config.targetFPS = 60;
        config.fullscreen = false;
        config.vsyncEnabled = true;
        config.resizable = true;
        return config;
    }
};

int main(int argc, char* argv[]) {
    ${project_name}Game game;
    return game.run();
}
EOF
}

# Create minimal example
create_minimal_main() {
    local project_dir="$1"
    local project_name="$2"

    cat > "$project_dir/src/main.cpp" << EOF
// Minimal $project_name - Basic framework usage example
#include "framework/core/Game.h"

int main() {
    // Create game with default configuration
    framework::Game game;

    // Run the game loop
    return game.run();
}
EOF
}

# Create Pong example (placeholder for now)
create_pong_example() {
    local project_dir="$1"
    local project_name="$2"

    log_warning "Pong example not yet implemented, creating basic example instead"
    create_basic_main "$project_dir" "$project_name"
}

# Main script execution
main() {
    local project_name="$DEFAULT_PROJECT_NAME"
    local output_dir="$DEFAULT_OUTPUT_DIR"
    local verbose=false
    local force=false
    local minimal=false
    local example_type=""
    local git_init=false
    local check_deps_only=false

    # Parse command line arguments
    while [[ $# -gt 0 ]]; do
        case $1 in
            -h|--help)
                usage
                exit 0
                ;;
            -v|--verbose)
                verbose=true
                shift
                ;;
            -f|--force)
                force=true
                shift
                ;;
            --minimal)
                minimal=true
                example_type="minimal"
                shift
                ;;
            --example)
                example_type="$2"
                shift 2
                ;;
            --git-init)
                git_init=true
                shift
                ;;
            --check-deps)
                check_deps_only=true
                shift
                ;;
            -*)
                log_error "Unknown option: $1"
                usage
                exit 1
                ;;
            *)
                if [ -z "$project_name" ] || [ "$project_name" = "$DEFAULT_PROJECT_NAME" ]; then
                    project_name="$1"
                elif [ -z "$output_dir" ] || [ "$output_dir" = "$DEFAULT_OUTPUT_DIR" ]; then
                    output_dir="$1"
                else
                    log_error "Too many arguments"
                    usage
                    exit 1
                fi
                shift
                ;;
        esac
    done

    # Check dependencies only
    if [ "$check_deps_only" = "true" ]; then
        check_dependencies
        exit $?
    fi

    # Validate project name
    if [[ ! "$project_name" =~ ^[a-zA-Z][a-zA-Z0-9_]*$ ]]; then
        log_error "Invalid project name: '$project_name'"
        log_error "Project name must start with a letter and contain only letters, numbers, and underscores"
        exit 1
    fi

    # Check dependencies
    if ! check_dependencies; then
        log_error "Please install missing dependencies before creating a project"
        exit 1
    fi

    # Prepare project directory
    local project_dir="$output_dir/$project_name"

    if [ -d "$project_dir" ]; then
        if [ "$force" = "false" ]; then
            log_error "Directory '$project_dir' already exists"
            log_error "Use --force to overwrite or choose a different name/location"
            exit 1
        else
            log_warning "Removing existing directory '$project_dir'"
            rm -rf "$project_dir"
        fi
    fi

    # Create project
    log_info "Creating new project '$project_name' in '$project_dir'"

    create_project_structure "$project_name" "$project_dir" "false" "$example_type"

    # Initialize git repository if requested
    if [ "$git_init" = "true" ] && command -v git &> /dev/null; then
        log_info "Initializing git repository..."
        cd "$project_dir"
        git init
        git add .
        git commit -m "Initial commit: Created $project_name from framework template"
        cd - > /dev/null
    fi

    # Success message
    log_success "Project '$project_name' created successfully!"
    echo
    echo "Next steps:"
    echo "  cd $project_dir"
    echo "  mkdir build && cd build"
    echo "  cmake .."
    echo "  make"
    echo "  ./$project_name"
    echo

    if [ "$verbose" = "true" ]; then
        log_info "Project structure:"
        find "$project_dir" -type f | head -20
    fi
}

# Run main function
main "$@"
EOF