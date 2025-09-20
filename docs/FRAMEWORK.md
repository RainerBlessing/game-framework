# Game Framework Documentation

## Overview

This framework provides a complete foundation for creating 2D games in C++ using SDL2 and wxWidgets. It abstracts common game development patterns into reusable components while maintaining flexibility for game-specific implementations.

## Architecture

The framework is organized into several key subsystems:

- **Core**: Game lifecycle, scene management, and main game loop
- **Rendering**: Abstract rendering interface with SDL2 implementation
- **Input**: Unified input handling for keyboard, mouse, and controllers
- **UI**: wxWidgets integration with customizable application frames
- **Assets**: Resource loading and management system

## Quick Start

### 1. Basic Game Setup

```cpp
#include "framework/core/Game.h"

class MyGame : public framework::Game {
public:
    MyGame() {
        framework::GameConfig config;
        config.title = "My Game";
        config.windowWidth = 800;
        config.windowHeight = 600;
        config.targetFPS = 60;
        setConfig(config);
    }

    void onUpdate(float deltaTime) override {
        // Game update logic here
    }

    void onRender() override {
        // Game rendering logic here
        auto renderer = getRenderer();
        if (renderer) {
            renderer->clear();
            // Your rendering code
            renderer->present();
        }
    }
};

int main() {
    MyGame game;
    return game.run();
}
```

### 2. Scene-Based Games

```cpp
#include "framework/core/SceneManager.h"

class MenuScene : public framework::IScene {
    void onEnter() override { /* Initialize menu */ }
    void onUpdate(float deltaTime) override { /* Update menu */ }
    void onRender() override { /* Render menu */ }
    void onExit() override { /* Cleanup menu */ }
};

class GameplayScene : public framework::IScene {
    void onEnter() override { /* Start game */ }
    void onUpdate(float deltaTime) override { /* Update gameplay */ }
    void onRender() override { /* Render game */ }
    void onExit() override { /* Cleanup game */ }
};

// In your game class:
void MyGame::init() {
    auto sceneManager = getSceneManager();
    sceneManager->pushScene(std::make_shared<MenuScene>());
}
```

## Core Components

### Game Class

The `framework::Game` class is the main entry point for your game. It provides:

- **Configuration Management**: Set window size, title, FPS, fullscreen mode
- **Framework Integration**: Access to all framework subsystems
- **Game Loop**: Automatic update/render loop with delta time
- **Platform Abstraction**: Works on Windows, Linux, and macOS

**Key Methods:**
- `getConfig()` / `setConfig()`: Manage game configuration
- `getRenderer()`: Access the rendering system
- `getInputManager()`: Access input handling
- `getSceneManager()`: Access scene management
- `run()`: Start the game loop

### Scene Management

Scenes represent different states of your game (menu, gameplay, pause, etc.):

```cpp
class MyScene : public framework::IScene {
public:
    void onEnter() override {
        // Called when scene becomes active
    }

    void onUpdate(float deltaTime) override {
        // Called every frame for game logic
    }

    void onRender() override {
        // Called every frame for rendering
    }

    void onExit() override {
        // Called when scene is removed
    }

    bool isPaused() const override { return false; }
    bool isTransparent() const override { return false; }
};
```

**Scene Stack Operations:**
- `pushScene()`: Add scene on top of stack
- `popScene()`: Remove top scene
- `replaceScene()`: Replace top scene
- `clearScenes()`: Remove all scenes

### Game Loop

The framework provides a fixed timestep game loop with:

- **Consistent Updates**: Game logic runs at fixed intervals
- **Variable Rendering**: Rendering adapts to display refresh rate
- **Frame Rate Control**: Configurable target FPS
- **Delta Time**: Smooth interpolation for visual updates

## Rendering System

### IRenderer Interface

The rendering system is abstracted through the `IRenderer` interface:

```cpp
auto renderer = game.getRenderer();
renderer->clear();                              // Clear screen
renderer->setColor(255, 0, 0);                 // Set red color
renderer->drawRect(10, 10, 100, 50);           // Draw rectangle
renderer->drawCircle(200, 200, 25);            // Draw circle
renderer->drawText("Hello", 50, 50);           // Draw text
renderer->present();                           // Display frame
```

### Color System

```cpp
framework::Color red = framework::Color::Red();
framework::Color custom(128, 64, 192);         // RGB values
renderer->setColor(custom);
```

### Surface Management

For advanced rendering, you can work with surfaces directly:

```cpp
framework::Surface surface(width, height);
surface.fill(framework::Color::Blue());
surface.setPixel(x, y, framework::Color::White());
renderer->blitSurface(surface, destX, destY);
```

## Input System

### Input Manager

The `InputManager` provides unified access to all input devices:

```cpp
auto input = game.getInputManager();

// Keyboard input
if (input->isKeyPressed(SDL_SCANCODE_SPACE)) {
    // Space key is currently pressed
}

if (input->wasKeyJustPressed(SDL_SCANCODE_RETURN)) {
    // Enter key was just pressed this frame
}

// Mouse input
auto mousePos = input->getMousePosition();
if (input->isMouseButtonPressed(framework::MouseButton::Left)) {
    // Left mouse button is pressed
}
```

### Input Events

For event-driven input handling:

```cpp
void MyGame::onUpdate(float deltaTime) {
    auto input = getInputManager();
    auto events = input->getEvents();

    for (const auto& event : events) {
        if (event.type == framework::InputEventType::KeyDown) {
            handleKeyPress(event.keyCode);
        }
    }
}
```

### Key Mapping

Configure custom key mappings:

```cpp
framework::KeyMapper mapper;
mapper.addMapping("jump", SDL_SCANCODE_SPACE);
mapper.addMapping("fire", SDL_SCANCODE_LCTRL);

if (input->isActionPressed(mapper.getMapping("jump"))) {
    player.jump();
}
```

## UI Integration

### Application Frame

For wxWidgets integration, extend `ApplicationFrame`:

```cpp
class MyGameFrame : public framework::ApplicationFrame {
public:
    MyGameFrame() : ApplicationFrame("My Game") {
        createMenus();
        createRenderPanel();
    }

private:
    void createMenus() {
        auto fileMenu = new wxMenu;
        fileMenu->Append(wxID_NEW, "&New Game\tCtrl+N");
        fileMenu->Append(wxID_EXIT, "E&xit\tAlt+X");

        auto menuBar = new wxMenuBar;
        menuBar->Append(fileMenu, "&File");
        SetMenuBar(menuBar);
    }
};
```

### Render Panel

Integrate SDL rendering with wxWidgets:

```cpp
class MyRenderPanel : public framework::RenderPanel {
public:
    MyRenderPanel(wxWindow* parent) : RenderPanel(parent) {
        setGame(std::make_shared<MyGame>());
    }

protected:
    void onPaint() override {
        auto game = getGame();
        if (game) {
            game->render();
        }
    }
};
```

## Asset Management

### Asset Manager

Load and manage game resources:

```cpp
auto assetManager = game.getAssetManager();

// Load textures
auto playerTexture = assetManager->loadTexture("player.png");
auto backgroundTexture = assetManager->loadTexture("background.jpg");

// Assets are automatically cached and reference counted
auto sameTexture = assetManager->loadTexture("player.png"); // Returns cached version
```

### Texture Loading

The framework supports common image formats:

```cpp
framework::TextureLoader loader;
auto surface = loader.loadSurface("sprites/player.png");
auto texture = loader.loadTexture("sprites/enemy.png");
```

## Configuration System

### Game Configuration

```cpp
framework::GameConfig config;
config.title = "My Game";
config.windowWidth = 1024;
config.windowHeight = 768;
config.fullscreen = false;
config.targetFPS = 60;
config.vsync = true;

game.setConfig(config);
```

### Configuration Files

Load settings from files:

```cpp
framework::Config config;
config.loadFromFile("game.json");

std::string playerName = config.getString("player.name", "Player");
int difficulty = config.getInt("game.difficulty", 1);
bool soundEnabled = config.getBool("audio.enabled", true);
```

## Advanced Features

### Custom Scenes with Transitions

```cpp
class FadeTransition : public framework::IScene {
    float fadeTime = 1.0f;
    float currentTime = 0.0f;
    std::shared_ptr<IScene> nextScene;

public:
    void onUpdate(float deltaTime) override {
        currentTime += deltaTime;
        if (currentTime >= fadeTime) {
            auto sceneManager = getSceneManager();
            sceneManager->replaceScene(nextScene);
        }
    }

    void onRender() override {
        // Render fade effect
        auto renderer = getRenderer();
        float alpha = currentTime / fadeTime;
        renderer->setColor(0, 0, 0, static_cast<uint8_t>(alpha * 255));
        renderer->drawRect(0, 0, getConfig().windowWidth, getConfig().windowHeight);
    }
};
```

### Performance Monitoring

```cpp
void MyGame::onUpdate(float deltaTime) {
    auto gameLoop = getGameLoop();
    float fps = gameLoop->getCurrentFPS();
    float frameTime = gameLoop->getFrameTime();

    if (fps < 30.0f) {
        // Performance warning
    }
}
```

## Best Practices

### 1. Resource Management

- Use RAII for all resources
- Load assets through AssetManager for automatic caching
- Clean up resources in scene `onExit()` methods

### 2. Scene Design

- Keep scenes focused on single responsibilities
- Use scene stack for overlay UI (pause menus, dialogs)
- Implement proper state transitions

### 3. Input Handling

- Check for input in `onUpdate()`, not `onRender()`
- Use key mapping for configurable controls
- Handle both continuous and discrete input appropriately

### 4. Rendering Performance

- Minimize draw calls by batching similar operations
- Use appropriate color depths and surface formats
- Clear only when necessary

### 5. Cross-Platform Compatibility

- Test on multiple platforms regularly
- Use framework abstractions instead of platform-specific APIs
- Handle different screen resolutions and aspect ratios

## Framework Extensions

The framework is designed to be extensible. Common extension points:

### Custom Renderers

```cpp
class OpenGLRenderer : public framework::IRenderer {
    // Implement OpenGL-based rendering
};
```

### Custom Asset Loaders

```cpp
class AudioLoader : public framework::AssetLoader {
    std::shared_ptr<Asset> loadAsset(const std::string& path) override {
        // Load audio files
    }
};
```

### Custom Input Devices

```cpp
class GamepadManager : public framework::InputDevice {
    // Handle gamepad input
};
```

## Examples

The framework includes three example projects demonstrating different complexity levels:

1. **Minimal Example**: Basic rendering and input
2. **Pong**: Scene management and collision detection
3. **Snake**: Advanced features including menus, scoring, and state persistence

Study these examples to understand framework usage patterns and best practices.

## Troubleshooting

### Common Issues

**Game window doesn't appear:**
- Check that SDL2 and wxWidgets are properly installed
- Verify renderer initialization in game constructor

**Input not working:**
- Ensure InputManager is properly initialized
- Check that events are being processed in game loop

**Assets not loading:**
- Verify file paths are correct and relative to executable
- Check that asset files exist and are readable

**Poor performance:**
- Profile your rendering code for bottlenecks
- Reduce draw calls and optimize asset sizes
- Consider using texture atlases for sprites

### Debug Mode

Enable debug output by compiling with DEBUG flag:

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

This enables additional logging and error checking throughout the framework.