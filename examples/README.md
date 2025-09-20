# Framework Examples

This directory contains example projects demonstrating various features and capabilities of the game framework. Each example is designed to be educational and serve as a reference for specific framework concepts.

## Available Examples

### 1. Minimal Example (`minimal/`)
**Difficulty: Beginner**

The simplest possible framework usage. Perfect for getting started.

- **Purpose**: Learn basic framework structure and lifecycle
- **Features**: Simple rendering, animation, basic configuration
- **Topics**: Game class inheritance, lifecycle methods, basic rendering
- **Runtime**: A window with animated colors and shapes

### 2. Pong Example (`pong/`)
**Difficulty: Intermediate** *(Coming Soon)*

Classic Pong game implementation showing intermediate concepts.

- **Purpose**: Learn scene management and game mechanics
- **Features**: Scene transitions, collision detection, score tracking
- **Topics**: Scene management, input handling, physics, game state
- **Runtime**: Playable Pong game with menu and gameplay scenes

### 3. Snake Example (`snake/`)
**Difficulty: Advanced** *(Coming Soon)*

Snake game demonstrating advanced framework features.

- **Purpose**: Learn complex state management and asset loading
- **Features**: Grid-based movement, asset loading, sound effects, high scores
- **Topics**: Advanced state management, asset system, save/load, audio
- **Runtime**: Full-featured Snake game with multiple game modes

## Building Examples

### Build All Examples

From the project root:

```bash
mkdir build && cd build
cmake ..
make examples
```

### Build Specific Examples

```bash
# Only build minimal example
cmake .. -DBUILD_MINIMAL_EXAMPLE=ON -DBUILD_PONG_EXAMPLE=OFF -DBUILD_SNAKE_EXAMPLE=OFF
make

# Disable all examples
cmake .. -DBUILD_EXAMPLES=OFF
make
```

### Run Examples

#### Easy Method (Recommended)

```bash
# From the examples directory:
cd examples
./run_examples.sh minimal       # Run minimal example
./run_examples.sh               # Show available examples
```

#### Direct Method

```bash
# From project root after building:
./examples/minimal/minimal_game
./examples/pong/pong_game          # When available
./examples/snake/snake_game        # When available
```

#### Requirements for Running

- **Graphics Environment**: X11 (Linux), display system available
- **Permissions**: Executable permissions on example files
- **Dependencies**: SDL2 and wxWidgets runtime libraries

## Learning Path

### For Framework Beginners

1. **Start with `minimal/`**: Understand basic concepts
   - Game class structure
   - Lifecycle methods
   - Basic rendering
   - Configuration setup

2. **Study the code**: Read comments and understand each part
   - `main.cpp`: Entry point and error handling
   - `MinimalGame.h`: Class structure and method declarations
   - `MinimalGame.cpp`: Implementation details

3. **Experiment**: Make small modifications
   - Change colors and shapes
   - Adjust animation speed
   - Add new visual elements

### For Intermediate Developers

1. **Move to `pong/`**: Learn scene management *(When available)*
   - Multiple scenes (menu, gameplay, game over)
   - Scene transitions
   - Game mechanics and collision detection

2. **Understand input handling**: Responsive controls
   - Keyboard input processing
   - Game state changes based on input

### For Advanced Developers

1. **Explore `snake/`**: Complex state management *(When available)*
   - Grid-based gameplay systems
   - Asset loading and management
   - Sound and music integration
   - Save/load systems

2. **Framework extension**: Create your own examples
   - Use template generation script
   - Implement custom features
   - Contribute back to the project

## Framework Concepts by Example

| Concept | Minimal | Pong | Snake |
|---------|---------|------|-------|
| Basic Lifecycle | ✅ | ✅ | ✅ |
| Simple Rendering | ✅ | ✅ | ✅ |
| Scene Management | ❌ | ✅ | ✅ |
| Input Handling | Basic | ✅ | ✅ |
| Collision Detection | ❌ | ✅ | ✅ |
| Asset Loading | ❌ | ❌ | ✅ |
| Audio System | ❌ | ❌ | ✅ |
| Save/Load | ❌ | ❌ | ✅ |
| Menu Systems | ❌ | ✅ | ✅ |
| Game States | ❌ | ✅ | ✅ |

## Creating Your Own Example

Use the template generation script to create new projects:

```bash
# Create a new project based on the framework
./scripts/create_template.sh MyGame ~/projects/

# Or create a minimal starting point
./scripts/create_template.sh --minimal SimpleGame
```

## Common Issues

### Build Problems

1. **Framework not found**: Make sure you build the main project first
2. **Missing dependencies**: Install SDL2 and wxWidgets development libraries
3. **CMake errors**: Ensure CMake 3.10 or newer is installed

### Runtime Issues

1. **Window doesn't appear**: Check if display/X11 is available (on Linux)
2. **Slow performance**: Try disabling VSync in the game configuration
3. **Controls not working**: Make sure the window has focus

## Contributing

To add a new example:

1. Create a directory under `examples/`
2. Follow the pattern from `minimal/`
3. Add CMakeLists.txt configuration
4. Include comprehensive documentation
5. Update this README

Example contributions are welcome! Please ensure:
- Clear, commented code
- Educational value
- Follows framework patterns
- Includes documentation
- Works cross-platform

## Support

If you have questions about the examples:

1. Read the individual example READMEs
2. Study the source code comments
3. Check the main framework documentation
4. Create an issue with specific questions

Happy coding with the framework! 🎮