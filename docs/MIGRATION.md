# Migration Guide: From XGSEmu to Game Framework

This guide helps you migrate existing XGSEmu code to use the new game framework architecture. The framework extracts and generalizes the game development patterns from XGSEmu into reusable components.

## Overview of Changes

The transformation from XGSEmu to the game framework involves:

1. **Modular Architecture**: Code is now organized into framework modules (core, rendering, input, ui, assets)
2. **Abstract Interfaces**: Hardware-specific operations are abstracted behind interfaces
3. **Scene Management**: Game states are now managed through a scene system
4. **Component Separation**: Framework components are separated from application logic
5. **Template Structure**: Project can be used as a template for new games

## Quick Migration Checklist

- [ ] Update includes to use framework headers
- [ ] Replace direct SDL calls with framework interfaces
- [ ] Convert game logic to scene-based architecture
- [ ] Update rendering code to use IRenderer interface
- [ ] Migrate input handling to InputManager
- [ ] Update build system to link against framework
- [ ] Test functionality with new architecture

## Step-by-Step Migration

### Step 1: Update Project Structure

**Before (XGSEmu structure):**
```
src/
├── main.cpp
├── xgsemu.h/cpp
├── xgsemuframe.h/cpp
├── sdlpanel.h/cpp
├── Video.h/cpp
└── ...
```

**After (Framework structure):**
```
framework/
├── core/
├── rendering/
├── input/
├── ui/
└── assets/
src/          (your game code)
examples/     (example projects)
docs/         (documentation)
```

**Migration Steps:**
1. Keep your existing `src/` directory for game-specific code
2. Framework code is now in `framework/` directory
3. Update your CMakeLists.txt to link against the framework library

### Step 2: Update Main Application

**Before (XGSEmu main.cpp):**
```cpp
#include "xgsemu.h"
#include <wx/wx.h>

class XGSEmuApp : public wxApp {
public:
    virtual bool OnInit();
};

bool XGSEmuApp::OnInit() {
    XGSEmuFrame* frame = new XGSEmuFrame();
    frame->Show(true);
    return true;
}

wxIMPLEMENT_APP(XGSEmuApp);
```

**After (Framework-based main.cpp):**
```cpp
#include "framework/core/Game.h"
#include "MyGame.h"  // Your game class

int main() {
    MyGame game;
    return game.run();
}

// For wxWidgets applications:
#include "framework/ui/ApplicationFrame.h"
#include <wx/wx.h>

class MyGameApp : public wxApp {
public:
    virtual bool OnInit() {
        auto frame = new MyGameFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyGameApp);
```

### Step 3: Convert Game Class

**Before (XGSEmu class):**
```cpp
class XGSEmu {
    CPU *cpu;
    Video *video;
    // ... emulator-specific members

public:
    XGSEmu();
    ~XGSEmu();
    void LoadFile(const wxString& filename);
    void Run();
    void Stop();
    // ... emulator-specific methods
};
```

**After (Framework Game class):**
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

    void onInit() override {
        // Initialize your game components
        // Load assets, set up initial scene, etc.
    }

    void onUpdate(float deltaTime) override {
        // Update game logic
        // Process input, update entities, etc.
    }

    void onRender() override {
        auto renderer = getRenderer();
        renderer->clear();

        // Render your game

        renderer->present();
    }

    void onCleanup() override {
        // Clean up resources
    }
};
```

### Step 4: Migrate Rendering Code

**Before (XGSEmu Video class usage):**
```cpp
#include "Video.h"

Video* video = new Video();
video->SetVideoMode(800, 600);
video->Clear();
video->SetPixel(x, y, color);
video->Present();
```

**After (Framework IRenderer usage):**
```cpp
#include "framework/rendering/IRenderer.h"

auto renderer = getRenderer();  // Get from Game class
renderer->clear();
renderer->setColor(255, 0, 0);  // Red color
renderer->drawPixel(x, y);
renderer->drawRect(10, 10, 100, 50);
renderer->present();
```

**Color Migration:**
```cpp
// Before: Direct RGB values
video->SetPixel(x, y, RGB(255, 0, 0));

// After: Framework Color class
renderer->setColor(framework::Color::Red());
// or
renderer->setColor(framework::Color(255, 0, 0));
```

### Step 5: Migrate Input Handling

**Before (XGSEmu SDLPanel input):**
```cpp
#include "sdlpanel.h"

void SDLPanel::OnKeyDown(wxKeyEvent& event) {
    int keyCode = event.GetKeyCode();
    if (keyCode == WXK_SPACE) {
        // Handle space key
    }
}
```

**After (Framework InputManager):**
```cpp
#include "framework/input/InputManager.h"

void MyGame::onUpdate(float deltaTime) {
    auto input = getInputManager();

    if (input->isKeyPressed(SDL_SCANCODE_SPACE)) {
        // Handle space key (continuous)
    }

    if (input->wasKeyJustPressed(SDL_SCANCODE_RETURN)) {
        // Handle enter key (single press)
    }

    // Mouse input
    if (input->isMouseButtonPressed(framework::MouseButton::Left)) {
        auto mousePos = input->getMousePosition();
        // Handle mouse click at mousePos
    }
}
```

### Step 6: Implement Scene Management

**Before (XGSEmu monolithic structure):**
```cpp
class XGSEmu {
    enum State { STOPPED, RUNNING, PAUSED };
    State currentState;

    void Run() {
        while (running) {
            ProcessInput();
            if (currentState == RUNNING) {
                UpdateEmulation();
            }
            Render();
        }
    }
};
```

**After (Framework scene-based structure):**
```cpp
#include "framework/core/IScene.h"
#include "framework/core/SceneManager.h"

class MenuScene : public framework::IScene {
public:
    void onEnter() override {
        // Initialize menu
    }

    void onUpdate(float deltaTime) override {
        auto input = getGame()->getInputManager();
        if (input->wasKeyJustPressed(SDL_SCANCODE_RETURN)) {
            // Switch to game scene
            auto sceneManager = getGame()->getSceneManager();
            sceneManager->replaceScene(std::make_shared<GameScene>());
        }
    }

    void onRender() override {
        auto renderer = getGame()->getRenderer();
        renderer->clear();
        renderer->drawText("Main Menu", 100, 100);
        renderer->present();
    }

    void onExit() override {
        // Cleanup menu
    }

    bool isPaused() const override { return false; }
    bool isTransparent() const override { return false; }
};

class GameScene : public framework::IScene {
    // Implement game logic scene
};

// In your Game class:
void MyGame::onInit() {
    auto sceneManager = getSceneManager();
    sceneManager->pushScene(std::make_shared<MenuScene>());
}
```

### Step 7: Migrate UI Components

**Before (XGSEmu Frame):**
```cpp
#include "xgsemuframe.h"

class XGSEmuFrame : public wxFrame {
public:
    XGSEmuFrame();
    void OnMenuNew(wxCommandEvent& event);
    void OnMenuExit(wxCommandEvent& event);

private:
    SDLPanel* m_panel;
    XGSEmu* m_emulator;
};
```

**After (Framework ApplicationFrame):**
```cpp
#include "framework/ui/ApplicationFrame.h"
#include "framework/ui/RenderPanel.h"

class MyGameFrame : public framework::ApplicationFrame {
public:
    MyGameFrame() : ApplicationFrame("My Game") {
        createMenus();
        createRenderPanel();
    }

protected:
    void createMenus() override {
        auto fileMenu = new wxMenu;
        fileMenu->Append(wxID_NEW, "&New Game\tCtrl+N");
        fileMenu->Append(wxID_EXIT, "E&xit\tAlt+X");

        auto menuBar = new wxMenuBar;
        menuBar->Append(fileMenu, "&File");
        SetMenuBar(menuBar);
    }

    void onNew(wxCommandEvent& event) override {
        // Start new game
        auto game = getGame();
        if (game) {
            game->restart();
        }
    }

private:
    void createRenderPanel() {
        auto panel = new framework::RenderPanel(this);
        panel->setGame(std::make_shared<MyGame>());
        panel->startRendering();
    }
};
```

### Step 8: Migrate Asset Loading

**Before (XGSEmu file handling):**
```cpp
#include "filehandler.h"

FileHandler* fileHandler = new FileHandler();
unsigned char* data = fileHandler->LoadFile("data.bin");
// Manual memory management
```

**After (Framework AssetManager):**
```cpp
#include "framework/assets/AssetManager.h"

void MyGame::onInit() {
    auto assetManager = getAssetManager();

    // Load textures
    auto playerSprite = assetManager->loadTexture("sprites/player.png");
    auto backgroundTexture = assetManager->loadTexture("backgrounds/level1.jpg");

    // Assets are automatically cached and managed
}
```

### Step 9: Update Build System

**Before (XGSEmu CMakeLists.txt):**
```cmake
# Application-specific build with inline framework code
file(GLOB SOURCES "src/*.cpp")
add_executable(xgsemu ${SOURCES})
target_link_libraries(xgsemu ${SDL2_LIBRARIES} ${wxWidgets_LIBRARIES})
```

**After (Framework-based CMakeLists.txt):**
```cmake
# Use framework as library
add_subdirectory(framework)

# Your game sources
file(GLOB GAME_SOURCES "src/*.cpp")
add_executable(mygame ${GAME_SOURCES})

# Link against framework and its dependencies
target_link_libraries(mygame framework ${SDL2_LIBRARIES} ${wxWidgets_LIBRARIES})
target_include_directories(mygame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/framework)
```

## Common Migration Patterns

### Pattern 1: State Management

**Before:**
```cpp
enum EmulatorState { STOPPED, RUNNING, PAUSED };
EmulatorState state = STOPPED;

void HandleInput() {
    if (key == SPACE && state == STOPPED) {
        state = RUNNING;
    }
}
```

**After:**
```cpp
class PausedScene : public framework::IScene { /* ... */ };
class RunningScene : public framework::IScene { /* ... */ };

void HandleInput() {
    if (key == SPACE) {
        auto sceneManager = getGame()->getSceneManager();
        sceneManager->pushScene(std::make_shared<RunningScene>());
    }
}
```

### Pattern 2: Rendering Abstraction

**Before:**
```cpp
SDL_Surface* surface = SDL_CreateRGBSurface(0, width, height, 32, 0, 0, 0, 0);
SDL_FillRect(surface, NULL, SDL_MapRGB(surface->format, r, g, b));
SDL_BlitSurface(surface, NULL, screen, &destRect);
```

**After:**
```cpp
framework::Surface surface(width, height);
surface.fill(framework::Color(r, g, b));
renderer->blitSurface(surface, destRect.x, destRect.y);
```

### Pattern 3: Configuration Management

**Before:**
```cpp
int windowWidth = 800;
int windowHeight = 600;
bool fullscreen = false;
// Hard-coded or scattered configuration
```

**After:**
```cpp
framework::GameConfig config;
config.windowWidth = 800;
config.windowHeight = 600;
config.fullscreen = false;
config.targetFPS = 60;
setConfig(config);

// Or load from file:
framework::Config fileConfig;
fileConfig.loadFromFile("config.json");
config.windowWidth = fileConfig.getInt("window.width", 800);
```

## Troubleshooting Common Issues

### Issue 1: Undefined Framework Symbols

**Problem:** Linker errors about undefined framework symbols.

**Solution:**
```cmake
# Ensure framework is properly linked
target_link_libraries(yourgame framework)

# Ensure framework includes are available
target_include_directories(yourgame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/framework)
```

### Issue 2: SDL Context Issues

**Problem:** Multiple SDL initialization attempts or context conflicts.

**Solution:**
The framework handles SDL initialization automatically. Remove manual SDL initialization:

```cpp
// Remove these from your code:
// SDL_Init(SDL_INIT_VIDEO);
// SDL_CreateWindow(...);
// SDL_CreateRenderer(...);

// Framework handles initialization through Game::run()
```

### Issue 3: wxWidgets Event Handling

**Problem:** Events not being processed correctly with framework.

**Solution:**
```cpp
// Ensure your frame derives from ApplicationFrame
class MyFrame : public framework::ApplicationFrame {
    // Use virtual event handlers
    void onNew(wxCommandEvent& event) override { /* ... */ }
};

// In your render panel:
class MyPanel : public framework::RenderPanel {
    void onKeyDown(wxKeyEvent& event) override {
        // Handle wxWidgets events
        // Forward to framework if needed
        auto input = getGame()->getInputManager();
        // ...
    }
};
```

### Issue 4: Scene Transitions

**Problem:** Scenes not transitioning correctly or crashing.

**Solution:**
```cpp
// Use shared_ptr for scene management
auto newScene = std::make_shared<MyScene>();
sceneManager->pushScene(newScene);

// Ensure proper cleanup in onExit()
void MyScene::onExit() {
    // Clean up scene resources
    // Framework handles scene destruction
}
```

## Performance Considerations

### 1. Asset Loading

**Before (synchronous loading):**
```cpp
// Blocks game loop during loading
unsigned char* data = LoadFileBlocking("large_asset.bin");
```

**After (framework caching):**
```cpp
// Assets are cached automatically
auto texture = assetManager->loadTexture("large_texture.png");
// Subsequent loads return cached version
auto sameTexture = assetManager->loadTexture("large_texture.png");
```

### 2. Rendering Optimization

**Before (immediate mode):**
```cpp
for (int i = 0; i < 1000; i++) {
    SDL_RenderDrawPoint(renderer, points[i].x, points[i].y);
}
```

**After (batched operations):**
```cpp
std::vector<framework::Point> points;
// Collect points...
renderer->drawPoints(points);  // Single batched call
```

### 3. Input Polling

**Before (continuous polling):**
```cpp
while (true) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // Process every event
    }
}
```

**After (framework buffering):**
```cpp
void onUpdate(float deltaTime) {
    auto input = getInputManager();
    // Framework buffers and processes events efficiently
    if (input->wasKeyJustPressed(SDL_SCANCODE_SPACE)) {
        // Handle discrete input
    }
}
```

## Migration Checklist by Component

### Core Migration
- [ ] Replace main loop with `Game::run()`
- [ ] Convert application class to inherit from `framework::Game`
- [ ] Implement virtual methods: `onInit()`, `onUpdate()`, `onRender()`, `onCleanup()`
- [ ] Set up `GameConfig` with appropriate settings
- [ ] Test basic application startup and shutdown

### Rendering Migration
- [ ] Replace direct SDL rendering calls with `IRenderer` interface
- [ ] Convert color values to `framework::Color` objects
- [ ] Update surface operations to use `framework::Surface`
- [ ] Replace immediate rendering with frame-based rendering in `onRender()`
- [ ] Test rendering output matches original

### Input Migration
- [ ] Replace SDL event handling with `InputManager`
- [ ] Convert key codes to SDL_Scancode values
- [ ] Update input logic to use `isKeyPressed()` vs `wasKeyJustPressed()`
- [ ] Set up key mapping if needed for configurable controls
- [ ] Test all input functionality

### UI Migration
- [ ] Convert wxFrame to inherit from `ApplicationFrame`
- [ ] Replace custom panels with `RenderPanel`
- [ ] Update menu handling to use framework patterns
- [ ] Test UI functionality and event handling

### Asset Migration
- [ ] Replace file loading with `AssetManager`
- [ ] Update texture loading to use `TextureLoader`
- [ ] Set up asset search paths if needed
- [ ] Test asset loading and caching

### Build System Migration
- [ ] Update CMakeLists.txt to use framework as library
- [ ] Remove duplicate dependencies (framework provides them)
- [ ] Test build on all target platforms
- [ ] Verify linking and runtime behavior

## Best Practices for Migration

1. **Incremental Migration**: Migrate one component at a time, testing after each change
2. **Keep Original Code**: Maintain backup of original code during migration
3. **Test Thoroughly**: Verify functionality matches original after each migration step
4. **Follow Framework Patterns**: Study the examples to understand framework usage patterns
5. **Use Framework Services**: Prefer framework services over direct library access
6. **Document Changes**: Keep notes of changes made for future reference

## Getting Help

- **Framework Documentation**: See `docs/FRAMEWORK.md` for detailed usage guides
- **API Reference**: See `docs/API.md` for complete API documentation
- **Examples**: Study the minimal, Pong, and Snake examples for implementation patterns
- **Build Issues**: Check that all dependencies are correctly installed and linked
- **Runtime Issues**: Enable debug mode for additional logging and error information

The migration process transforms your XGSEmu-based code into a clean, modular game using the framework. Take your time with each step and test thoroughly to ensure a successful migration.