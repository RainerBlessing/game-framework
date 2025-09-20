# Minimal Game Example

This is the simplest possible example of using the game framework. It demonstrates the basic structure and lifecycle of a framework-based game.

## What This Example Shows

- **Basic Game Structure**: How to inherit from `framework::Game` and implement the core methods
- **Simple Rendering**: Drawing basic shapes and colors using the framework's rendering system
- **Animation**: Smooth color transitions and visual effects
- **Configuration**: Setting up window properties, FPS, and other game settings
- **Game Lifecycle**: Initialization, update loop, rendering, and cleanup

## Features Demonstrated

1. **Animated Background**: Slowly cycling through colors using HSV color space
2. **Shape Rendering**: Colored rectangles and borders
3. **Basic UI**: Instruction overlay with auto-hide functionality
4. **Framework Integration**: Proper use of framework services and lifecycle

## How to Build and Run

### From Project Root

```bash
# Build the entire project (includes examples)
mkdir build && cd build
cmake ..
make

# Run the minimal example
./examples/minimal/minimal_game
```

### From Example Directory

```bash
# If you've already built the main project
cd examples/minimal
../../build/examples/minimal/minimal_game
```

## What You'll See

When you run the example, you'll see:

- A window with a slowly changing background color (cycles through the spectrum)
- Four colored squares in the corners:
  - **Top-left**: Red
  - **Top-right**: Green
  - **Bottom-left**: Blue
  - **Bottom-right**: Yellow
- A white rectangle in the center with a black border
- An instruction overlay (automatically hides after 5 seconds)

## Controls

- **ESC**: Quit the game
- **SPACE**: Toggle instruction display on/off
- **F11**: Toggle fullscreen mode
- **R**: Reset color animation
- **H**: Show help in console
- **Mouse Click**: Show click coordinates in console

## Code Structure

```
minimal/
├── main.cpp          # Entry point and main() function
├── MinimalGame.h     # Game class declaration
├── MinimalGame.cpp   # Game class implementation
├── CMakeLists.txt    # Build configuration
└── README.md         # This file
```

### Key Files

- **`main.cpp`**: Contains the entry point and comprehensive comments explaining the framework
- **`MinimalGame.h/cpp`**: The game class showing how to extend `framework::Game`

## Learning Objectives

After studying this example, you should understand:

1. **Framework Inheritance Pattern**: How to create games by inheriting from `framework::Game`
2. **Lifecycle Methods**: When and how to use `onInitialize()`, `onUpdate()`, `onRender()`, etc.
3. **Configuration Setup**: How to configure window properties and game settings
4. **Basic Rendering**: How to use the framework's rendering system for simple graphics
5. **Framework Services**: How to access renderer, input, and other framework components

## Next Steps

Once you understand this minimal example, try:

1. **Modify the colors**: Change the color scheme or animation speed
2. **Add shapes**: Draw circles, lines, or other geometric shapes
3. **Handle input**: Override `onHandleEvent()` to respond to keyboard/mouse input
4. **Add sound**: Use the framework's audio system (if available)
5. **Progress to Pong**: Try the more complex `examples/pong/` example

## Framework Concepts Demonstrated

### Game Lifecycle
```cpp
// 1. Create game with configuration
MinimalGame game;

// 2. Framework calls onInitialize() once
bool onInitialize() override;

// 3. Framework calls these every frame:
void onUpdate(float deltaTime) override;  // Game logic
void onRender() override;                 // Drawing

// 4. Framework calls onCleanup() once on exit
void onCleanup() override;
```

### Rendering System
```cpp
// Get framework renderer
IRenderer* renderer = getRenderer();

// Clear screen with color
renderer->clear(Color::Blue());

// Draw shapes
renderer->drawRect(rect, Color::White());
```

### Configuration
```cpp
GameConfig config;
config.title = "My Game";
config.windowWidth = 800;
config.windowHeight = 600;
config.targetFPS = 60;
```

This minimal example provides a solid foundation for understanding the framework's architecture and serves as a template for creating your own games.