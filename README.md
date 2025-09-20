# Game Framework Template

A comprehensive C++ game development framework built on SDL2 and wxWidgets. This framework provides a solid foundation for creating 2D games with modern C++ patterns and cross-platform compatibility.

## Features

### 🎮 Complete Game Framework
- **Scene Management**: Stack-based scene system for menus, gameplay, and transitions
- **Game Loop**: Fixed timestep with interpolation for smooth gameplay
- **Asset Management**: Automatic caching and reference counting for resources
- **Configuration System**: Flexible JSON/INI configuration support

### 🎨 Rendering System
- **Abstract Interface**: Hardware-agnostic rendering through IRenderer
- **SDL2 Implementation**: High-performance 2D rendering with SDL2
- **Surface Management**: RAII-based surface handling with automatic cleanup
- **Color System**: Rich color support with predefined constants

### 🕹️ Input System
- **Unified Input**: Keyboard, mouse, and controller support through single interface
- **Event Processing**: Both polling and event-driven input handling
- **Key Mapping**: Configurable controls with runtime remapping
- **Action System**: Map logical actions to physical inputs

### 🖼️ UI Integration
- **wxWidgets Support**: Native UI with customizable application frames
- **Render Panels**: Seamless SDL rendering within wxWidgets applications
- **Menu System**: Extensible command pattern for menu actions
- **Cross-Platform**: Native look and feel on Windows, Linux, and macOS

## Quick Start

### 1. Clone and Build

```bash
git clone <repository-url>
cd game-framework-template
mkdir build && cd build
cmake ..
make
```

### 2. Run Examples

```bash
# Minimal example - basic framework usage
./examples/minimal/minimal_game

# Pong example - intermediate features
./examples/pong/pong_game

# Snake example - advanced features
./examples/snake/snake_game
```

### 3. Create Your First Game

```cpp
#include "framework/core/Game.h"

class MyGame : public framework::Game {
public:
    MyGame() {
        framework::GameConfig config;
        config.title = "My First Game";
        config.windowWidth = 800;
        config.windowHeight = 600;
        setConfig(config);
    }

    void onUpdate(float deltaTime) override {
        // Game logic here
    }

    void onRender() override {
        auto renderer = getRenderer();
        renderer->clear();
        renderer->setColor(framework::Color::Red());
        renderer->fillRect(100, 100, 200, 150);
        renderer->present();
    }
};

int main() {
    MyGame game;
    return game.run();
}
```

## Architecture Overview

The framework is organized into five main modules:

### Core Module (`framework/core/`)
- **Game**: Main application class with lifecycle management
- **GameLoop**: High-precision timing and frame rate control
- **SceneManager**: Scene stack management and transitions
- **Config**: Configuration file loading and management

### Rendering Module (`framework/rendering/`)
- **IRenderer**: Abstract rendering interface
- **SDL2Renderer**: SDL2-based renderer implementation
- **Surface**: RAII wrapper for SDL_Surface
- **Color**: RGBA color representation with utilities

### Input Module (`framework/input/`)
- **InputManager**: Centralized input handling
- **InputEvent**: Unified event structure
- **KeyMapper**: Configurable key mapping system

### UI Module (`framework/ui/`)
- **ApplicationFrame**: wxWidgets main window base class
- **RenderPanel**: SDL rendering within wxWidgets
- **MenuActions**: Command pattern for menu operations

### Assets Module (`framework/assets/`)
- **AssetManager**: Resource loading and caching
- **TextureLoader**: Image loading with format support

## Building from Source

### Prerequisites

- **CMake** 3.10 or later
- **C++11** compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **SDL2** 2.0.8 or later
- **wxWidgets** 3.1.0 or later

### Build Options

```bash
# Debug build (default)
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build (optimized)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Disable examples
cmake -DBUILD_EXAMPLES=OFF ..

# Disable tests
cmake -DBUILD_TESTS=OFF ..

# Framework as shared library
cmake -DFRAMEWORK_BUILD_SHARED=ON ..
```

### Platform-Specific Instructions

#### Linux (Ubuntu/Debian)
```bash
sudo apt install cmake build-essential libsdl2-dev libwxgtk3.0-gtk3-dev
```

#### macOS
```bash
brew install cmake sdl2 wxwidgets
```

#### Windows (MSYS2)
```bash
pacman -S cmake mingw-w64-x86_64-gcc mingw-w64-x86_64-sdl2 mingw-w64-x86_64-wxwidgets
```

## Examples

The framework includes three progressively complex examples:

### 1. Minimal Example
- **Purpose**: Basic framework usage
- **Features**: Simple rendering, input handling, window management
- **Files**: `examples/minimal/`
- **Run**: `./examples/minimal/minimal_game`

### 2. Pong Example
- **Purpose**: Intermediate game development
- **Features**: Scene management, collision detection, game states
- **Files**: `examples/pong/`
- **Run**: `./examples/pong/pong_game`

### 3. Snake Example
- **Purpose**: Advanced framework features
- **Features**: Complex state management, text rendering, configuration
- **Controls**: Arrow keys/WASD (movement), Space (action), P (pause), F11 (fullscreen)
- **Files**: `examples/snake/`
- **Run**: `./examples/snake/snake_game`

## Documentation

- **[Framework Guide](docs/FRAMEWORK.md)**: Comprehensive usage documentation
- **[API Reference](docs/API.md)**: Complete API documentation
- **[Migration Guide](docs/MIGRATION.md)**: Converting existing code to framework

## Testing

The framework includes comprehensive test coverage:

```bash
# Build and run tests
make unit_tests
./unit_tests

# Run specific test categories
./unit_tests --gtest_filter="Framework*"
./unit_tests --gtest_filter="Examples*"
```

### Test Categories
- **Framework Tests**: Core framework component testing
- **Integration Tests**: Example project compilation and functionality
- **Cross-Example Tests**: Compatibility and consistency testing

## Creating New Projects

### Using the Template Script

```bash
# Create new project from template
./scripts/create_template.sh MyGameProject /path/to/new/project

# Or manually copy framework
cp -r framework/ /path/to/new/project/
cp examples/minimal/* /path/to/new/project/src/
```

### Project Structure

```
MyGameProject/
├── framework/           # Framework library
├── src/                # Your game source code
├── assets/             # Game assets (images, sounds, etc.)
├── docs/               # Project documentation
├── CMakeLists.txt      # Build configuration
└── README.md           # Project description
```

## Framework Features in Detail

### Scene Management
```cpp
// Push overlay scene (pause menu)
sceneManager->pushScene(std::make_shared<PauseScene>());

// Replace scene (menu to game)
sceneManager->replaceScene(std::make_shared<GameplayScene>());

// Pop scene (return from pause)
sceneManager->popScene();
```

### Asset Loading
```cpp
auto assetManager = game.getAssetManager();
auto texture = assetManager->loadTexture("sprites/player.png");
// Texture is automatically cached for subsequent loads
```

### Input Handling
```cpp
auto input = game.getInputManager();

// Continuous input (movement)
if (input->isKeyPressed(SDL_SCANCODE_W)) {
    player.moveUp();
}

// Discrete input (actions)
if (input->wasKeyJustPressed(SDL_SCANCODE_SPACE)) {
    player.jump();
}
```

### Configuration
```cpp
framework::Config config;
config.loadFromFile("game.json");
int difficulty = config.getInt("gameplay.difficulty", 1);
bool soundEnabled = config.getBool("audio.enabled", true);
```

## Performance Features

- **Fixed Timestep**: Consistent physics regardless of framerate
- **Asset Caching**: Automatic resource deduplication
- **Efficient Rendering**: Minimal draw calls and state changes
- **Memory Management**: RAII throughout for leak-free operation

## Platform Support

| Platform | Status | Notes |
|----------|--------|-------|
| Linux    | ✅ Fully Supported | Tested on Ubuntu 20.04+ |
| Windows  | ✅ Fully Supported | MSVC 2017+, MinGW |
| macOS    | ✅ Fully Supported | Xcode 10+ |

## Contributing

1. Fork the repository
2. Create a feature branch
3. Add tests for new functionality
4. Ensure all tests pass
5. Submit a pull request

### Code Standards
- Follow existing code style (clang-format included)
- Add unit tests for new features
- Update documentation for API changes
- Maintain backwards compatibility

## Versioning

- **Major**: Breaking API changes
- **Minor**: New features, backwards compatible
- **Patch**: Bug fixes, no API changes

Current version: **0.7.0**

## License

This project is licensed under the GNU General Public License v2.0 - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- Built from the ground up for modern game development
- Built with [SDL2](https://www.libsdl.org/) for cross-platform multimedia
- UI powered by [wxWidgets](https://www.wxwidgets.org/) for native interfaces
- Testing with [Google Test](https://github.com/google/googletest)

## Support

- **Documentation**: See `docs/` directory for comprehensive guides
- **Examples**: Study the included example projects
- **Issues**: Report bugs and request features via GitHub issues
- **Discussions**: Join the community discussions for help and ideas