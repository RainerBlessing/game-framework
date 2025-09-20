# Framework API Reference

## Table of Contents

- [Core Module](#core-module)
- [Rendering Module](#rendering-module)
- [Input Module](#input-module)
- [UI Module](#ui-module)
- [Assets Module](#assets-module)

---

## Core Module

### framework::Game

**Header:** `framework/core/Game.h`

Base class for all games using the framework.

#### Public Methods

```cpp
// Configuration
void setConfig(const GameConfig& config);
GameConfig getConfig() const;

// Framework access
IRenderer* getRenderer() const;
InputManager* getInputManager() const;
SceneManager* getSceneManager() const;
AssetManager* getAssetManager() const;
GameLoop* getGameLoop() const;

// Game lifecycle
int run();
void quit();

// Virtual methods to override
virtual void onInit() {}
virtual void onUpdate(float deltaTime) {}
virtual void onRender() {}
virtual void onCleanup() {}
virtual void onEvent(const InputEvent& event) {}
```

#### Usage Example

```cpp
class MyGame : public framework::Game {
public:
    MyGame() {
        GameConfig config;
        config.title = "My Game";
        config.windowWidth = 800;
        config.windowHeight = 600;
        setConfig(config);
    }

    void onUpdate(float deltaTime) override {
        // Update game logic
    }

    void onRender() override {
        auto renderer = getRenderer();
        renderer->clear();
        // Render game
        renderer->present();
    }
};
```

### framework::GameConfig

**Header:** `framework/core/Game.h`

Configuration structure for game settings.

#### Public Members

```cpp
struct GameConfig {
    std::string title = "Game";
    int windowWidth = 800;
    int windowHeight = 600;
    bool fullscreen = false;
    int targetFPS = 60;
    bool vsync = true;
    bool resizable = false;
};
```

### framework::IScene

**Header:** `framework/core/IScene.h`

Interface for game scenes (states).

#### Public Methods

```cpp
// Lifecycle methods
virtual void onEnter() = 0;
virtual void onUpdate(float deltaTime) = 0;
virtual void onRender() = 0;
virtual void onExit() = 0;

// State methods
virtual bool isPaused() const = 0;
virtual bool isTransparent() const = 0;

// Framework access
Game* getGame() const;
void setGame(Game* game);
```

### framework::SceneManager

**Header:** `framework/core/SceneManager.h`

Manages scene stack and transitions.

#### Public Methods

```cpp
// Scene stack operations
void pushScene(std::shared_ptr<IScene> scene);
void popScene();
void replaceScene(std::shared_ptr<IScene> scene);
void clearScenes();

// Scene access
std::shared_ptr<IScene> getCurrentScene() const;
size_t getSceneCount() const;
bool isEmpty() const;

// Updates
void update(float deltaTime);
void render();
```

### framework::GameLoop

**Header:** `framework/core/GameLoop.h`

High-precision game loop with fixed timestep.

#### Public Methods

```cpp
// Loop control
void start();
void stop();
bool isRunning() const;

// Configuration
void setTargetFPS(int fps);
int getTargetFPS() const;

// Performance metrics
float getCurrentFPS() const;
float getFrameTime() const;
float getDeltaTime() const;

// Callbacks
void setUpdateCallback(std::function<void(float)> callback);
void setRenderCallback(std::function<void()> callback);
```

---

## Rendering Module

### framework::IRenderer

**Header:** `framework/rendering/IRenderer.h`

Abstract interface for rendering operations.

#### Public Methods

```cpp
// Basic operations
virtual void clear() = 0;
virtual void present() = 0;

// Color management
virtual void setColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) = 0;
virtual void setColor(const Color& color) = 0;

// Drawing primitives
virtual void drawPixel(int x, int y) = 0;
virtual void drawLine(int x1, int y1, int x2, int y2) = 0;
virtual void drawRect(int x, int y, int width, int height) = 0;
virtual void fillRect(int x, int y, int width, int height) = 0;
virtual void drawCircle(int centerX, int centerY, int radius) = 0;
virtual void fillCircle(int centerX, int centerY, int radius) = 0;

// Text rendering
virtual void drawText(const std::string& text, int x, int y) = 0;
virtual void drawText(const std::string& text, int x, int y, const Color& color) = 0;

// Surface operations
virtual void blitSurface(const Surface& surface, int destX, int destY) = 0;
virtual void blitSurface(const Surface& surface, const Rect& srcRect, int destX, int destY) = 0;

// Viewport and clipping
virtual void setViewport(int x, int y, int width, int height) = 0;
virtual Rect getViewport() const = 0;
virtual void setClipRect(const Rect& rect) = 0;
virtual void clearClipRect() = 0;
```

### framework::SDL2Renderer

**Header:** `framework/rendering/SDL2Renderer.h`

SDL2-based implementation of IRenderer.

#### Constructor

```cpp
SDL2Renderer(SDL_Window* window);
```

#### Public Methods

All methods from IRenderer interface plus:

```cpp
// SDL-specific methods
SDL_Renderer* getSDLRenderer() const;
SDL_Window* getWindow() const;

// Advanced rendering
void setBlendMode(SDL_BlendMode mode);
SDL_BlendMode getBlendMode() const;
```

### framework::Color

**Header:** `framework/rendering/IRenderer.h`

RGBA color representation.

#### Constructors

```cpp
Color();                                    // Default (black)
Color(uint8_t r, uint8_t g, uint8_t b);    // RGB
Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a);  // RGBA
```

#### Public Members

```cpp
uint8_t r, g, b, a;
```

#### Static Color Constants

```cpp
static Color Black();     // (0, 0, 0)
static Color White();     // (255, 255, 255)
static Color Red();       // (255, 0, 0)
static Color Green();     // (0, 255, 0)
static Color Blue();      // (0, 0, 255)
static Color Yellow();    // (255, 255, 0)
static Color Magenta();   // (255, 0, 255)
static Color Cyan();      // (0, 255, 255)
static Color Gray();      // (128, 128, 128)
static Color Transparent(); // (0, 0, 0, 0)
```

### framework::Surface

**Header:** `framework/rendering/Surface.h`

RAII wrapper for SDL_Surface.

#### Constructors

```cpp
Surface();                              // Empty surface
Surface(int width, int height);         // Create surface
Surface(SDL_Surface* surface);          // Wrap existing surface
Surface(const std::string& filename);   // Load from file
```

#### Public Methods

```cpp
// Properties
int getWidth() const;
int getHeight() const;
bool isValid() const;

// Pixel operations
void setPixel(int x, int y, const Color& color);
Color getPixel(int x, int y) const;
void fill(const Color& color);

// Surface operations
void blit(const Surface& src, int destX, int destY);
void blit(const Surface& src, const Rect& srcRect, int destX, int destY);

// Conversion
SDL_Surface* getSDLSurface() const;
```

### framework::Rect

**Header:** `framework/rendering/IRenderer.h`

Rectangle structure for rendering operations.

#### Constructor

```cpp
Rect(int x = 0, int y = 0, int width = 0, int height = 0);
```

#### Public Members

```cpp
int x, y, width, height;
```

#### Public Methods

```cpp
bool contains(int pointX, int pointY) const;
bool intersects(const Rect& other) const;
Rect intersection(const Rect& other) const;
```

---

## Input Module

### framework::InputManager

**Header:** `framework/input/InputManager.h`

Centralized input handling for all devices.

#### Public Methods

```cpp
// Initialization
void initialize();
void cleanup();

// Event processing
void processEvents();
std::vector<InputEvent> getEvents() const;
void clearEvents();

// Keyboard input
bool isKeyPressed(SDL_Scancode key) const;
bool wasKeyJustPressed(SDL_Scancode key) const;
bool wasKeyJustReleased(SDL_Scancode key) const;

// Mouse input
bool isMouseButtonPressed(MouseButton button) const;
bool wasMouseButtonJustPressed(MouseButton button) const;
bool wasMouseButtonJustReleased(MouseButton button) const;
Point getMousePosition() const;
Point getMouseDelta() const;

// Action mapping
bool isActionPressed(const std::string& action) const;
bool wasActionJustPressed(const std::string& action) const;
```

### framework::InputEvent

**Header:** `framework/input/InputEvent.h`

Unified input event structure.

#### Enumerations

```cpp
enum class InputEventType {
    KeyDown,
    KeyUp,
    MouseButtonDown,
    MouseButtonUp,
    MouseMotion,
    MouseWheel,
    WindowEvent,
    Quit
};

enum class MouseButton {
    Left = 1,
    Middle = 2,
    Right = 3
};
```

#### Structure

```cpp
struct InputEvent {
    InputEventType type;
    uint32_t timestamp;

    // Keyboard events
    SDL_Scancode keyCode;
    bool repeat;

    // Mouse events
    MouseButton mouseButton;
    int mouseX, mouseY;
    int mouseDeltaX, mouseDeltaY;
    int wheelX, wheelY;

    // Window events
    int windowWidth, windowHeight;

    InputEvent(InputEventType type);
};
```

### framework::KeyMapper

**Header:** `framework/input/KeyMapper.h`

Configurable key mapping system.

#### Public Methods

```cpp
// Mapping management
void addMapping(const std::string& action, SDL_Scancode key);
void removeMapping(const std::string& action);
void clearMappings();

// Key lookup
SDL_Scancode getMapping(const std::string& action) const;
std::vector<std::string> getActionsForKey(SDL_Scancode key) const;

// Configuration
void loadFromFile(const std::string& filename);
void saveToFile(const std::string& filename) const;
void setDefaultMappings();
```

### framework::Point

**Header:** `framework/input/InputManager.h`

2D point structure for coordinates.

#### Constructor

```cpp
Point(int x = 0, int y = 0);
```

#### Public Members

```cpp
int x, y;
```

---

## UI Module

### framework::ApplicationFrame

**Header:** `framework/ui/ApplicationFrame.h`

Base class for wxWidgets main windows.

#### Constructor

```cpp
ApplicationFrame(const wxString& title, const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize);
```

#### Public Methods

```cpp
// Menu system
virtual void createMenus() {}
virtual void createToolbar() {}
virtual void createStatusBar() {}

// Event handlers
virtual void onNew(wxCommandEvent& event) {}
virtual void onOpen(wxCommandEvent& event) {}
virtual void onSave(wxCommandEvent& event) {}
virtual void onExit(wxCommandEvent& event) {}
virtual void onAbout(wxCommandEvent& event) {}

// Game integration
void setGame(std::shared_ptr<Game> game);
std::shared_ptr<Game> getGame() const;
```

### framework::RenderPanel

**Header:** `framework/ui/RenderPanel.h`

SDL rendering panel for wxWidgets integration.

#### Constructor

```cpp
RenderPanel(wxWindow* parent, wxWindowID id = wxID_ANY,
           const wxPoint& pos = wxDefaultPosition,
           const wxSize& size = wxDefaultSize);
```

#### Public Methods

```cpp
// Game integration
void setGame(std::shared_ptr<Game> game);
std::shared_ptr<Game> getGame() const;

// Rendering control
void startRendering();
void stopRendering();
bool isRendering() const;

// SDL integration
SDL_Window* getSDLWindow() const;

// Virtual event handlers
virtual void onPaint() {}
virtual void onResize(wxSizeEvent& event) {}
virtual void onKeyDown(wxKeyEvent& event) {}
virtual void onKeyUp(wxKeyEvent& event) {}
virtual void onMouseDown(wxMouseEvent& event) {}
virtual void onMouseUp(wxMouseEvent& event) {}
virtual void onMouseMove(wxMouseEvent& event) {}
```

### framework::MenuAction

**Header:** `framework/ui/MenuActions.h`

Command pattern implementation for menu actions.

#### Public Methods

```cpp
virtual void execute() = 0;
virtual void undo() {}
virtual bool canUndo() const { return false; }
virtual std::string getDescription() const = 0;
```

### framework::MenuActionManager

**Header:** `framework/ui/MenuActions.h`

Manages menu actions and undo/redo functionality.

#### Public Methods

```cpp
// Action execution
void executeAction(std::unique_ptr<MenuAction> action);
void undo();
void redo();

// State queries
bool canUndo() const;
bool canRedo() const;
size_t getUndoStackSize() const;
size_t getRedoStackSize() const;

// Configuration
void setMaxUndoSteps(size_t maxSteps);
void clearHistory();
```

---

## Assets Module

### framework::AssetManager

**Header:** `framework/assets/AssetManager.h`

Centralized asset loading and caching system.

#### Public Methods

```cpp
// Texture loading
std::shared_ptr<Surface> loadTexture(const std::string& path);
std::shared_ptr<Surface> loadTexture(const std::string& path, const Color& colorKey);

// Generic asset loading
template<typename T>
std::shared_ptr<T> loadAsset(const std::string& path);

// Cache management
void unloadAsset(const std::string& path);
void unloadAllAssets();
void setMaxCacheSize(size_t maxSize);
size_t getCacheSize() const;

// Asset paths
void addSearchPath(const std::string& path);
void removeSearchPath(const std::string& path);
std::string findAsset(const std::string& filename) const;
```

### framework::TextureLoader

**Header:** `framework/assets/TextureLoader.h`

Specialized loader for image assets.

#### Public Methods

```cpp
// Surface loading
std::shared_ptr<Surface> loadSurface(const std::string& path);
std::shared_ptr<Surface> loadSurface(const std::string& path, const Color& colorKey);

// Format support
static bool isSupportedFormat(const std::string& extension);
static std::vector<std::string> getSupportedFormats();

// Image information
static bool getImageInfo(const std::string& path, int& width, int& height, int& channels);
```

### framework::Config

**Header:** `framework/core/Config.h`

Configuration file loading and management.

#### Public Methods

```cpp
// File operations
bool loadFromFile(const std::string& filename);
bool saveToFile(const std::string& filename) const;
void clear();

// Value access
std::string getString(const std::string& key, const std::string& defaultValue = "") const;
int getInt(const std::string& key, int defaultValue = 0) const;
float getFloat(const std::string& key, float defaultValue = 0.0f) const;
bool getBool(const std::string& key, bool defaultValue = false) const;

// Value setting
void setString(const std::string& key, const std::string& value);
void setInt(const std::string& key, int value);
void setFloat(const std::string& key, float value);
void setBool(const std::string& key, bool value);

// Key management
bool hasKey(const std::string& key) const;
void removeKey(const std::string& key);
std::vector<std::string> getKeys() const;
```

---

## Error Handling

### framework::FrameworkException

**Header:** `framework/core/Exception.h`

Base exception class for framework errors.

#### Constructor

```cpp
FrameworkException(const std::string& message);
```

#### Derived Exceptions

- `RenderingException`: Rendering system errors
- `InputException`: Input system errors
- `AssetException`: Asset loading errors
- `ConfigException`: Configuration errors

#### Usage

```cpp
try {
    auto texture = assetManager->loadTexture("missing.png");
} catch (const framework::AssetException& e) {
    std::cerr << "Asset error: " << e.what() << std::endl;
}
```

---

## Utility Functions

### framework::FileUtils

**Header:** `framework/core/FileUtils.h`

File system utilities.

#### Static Methods

```cpp
static bool fileExists(const std::string& path);
static bool directoryExists(const std::string& path);
static std::string getFileExtension(const std::string& path);
static std::string getFileName(const std::string& path);
static std::string getDirectory(const std::string& path);
static std::vector<std::string> listFiles(const std::string& directory);
static std::string joinPaths(const std::string& path1, const std::string& path2);
```

### framework::StringUtils

**Header:** `framework/core/StringUtils.h`

String manipulation utilities.

#### Static Methods

```cpp
static std::string trim(const std::string& str);
static std::string toLower(const std::string& str);
static std::string toUpper(const std::string& str);
static std::vector<std::string> split(const std::string& str, char delimiter);
static std::string join(const std::vector<std::string>& strings, const std::string& delimiter);
static bool startsWith(const std::string& str, const std::string& prefix);
static bool endsWith(const std::string& str, const std::string& suffix);
```

### framework::TimeUtils

**Header:** `framework/core/TimeUtils.h`

Time and timing utilities.

#### Static Methods

```cpp
static uint64_t getCurrentTimeMs();
static uint64_t getCurrentTimeMicros();
static void sleep(uint32_t milliseconds);
static std::string formatTime(uint64_t timeMs);
```

---

## Platform Compatibility

The framework supports the following platforms:

- **Windows**: Visual Studio 2017+, MinGW
- **Linux**: GCC 7+, Clang 5+
- **macOS**: Xcode 10+

### Required Dependencies

- **SDL2**: 2.0.8 or later
- **wxWidgets**: 3.1.0 or later
- **CMake**: 3.10 or later
- **C++11**: Standard library support

### Optional Dependencies

- **SDL2_image**: For additional image format support
- **SDL2_ttf**: For TrueType font rendering
- **GoogleTest**: For unit testing (development only)

---

## Version Information

**Current Version**: 0.7.0

**API Stability**: Stable for core interfaces, rendering, and input modules. UI and assets modules may have minor changes in future versions.

**Backwards Compatibility**: Maintained within major version. Deprecated APIs are marked and supported for at least one minor version.

For the latest updates and detailed changelog, see the project repository.