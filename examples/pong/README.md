# Pong Game Example

This is an intermediate example demonstrating advanced features of the game framework. It showcases game state management, collision detection, AI behavior, and real-time gameplay mechanics.

## What This Example Shows

- **Game State Management**: Menu, playing, paused, and game over states
- **Real-time Collision Detection**: Ball-paddle collision with realistic physics
- **AI Implementation**: Computer-controlled paddle with prediction algorithms
- **Score Tracking**: Win conditions and game progression
- **Advanced Input Handling**: Continuous and discrete input processing
- **Game Physics**: Velocity-based movement with increasing difficulty

## Features Demonstrated

1. **Multiple Game States**: Clean state transitions between menu, gameplay, pause, and game over
2. **Collision Physics**: AABB collision detection with angle-based ball reflection
3. **AI Behavior**: Predictive paddle movement with realistic difficulty balancing
4. **Dynamic Gameplay**: Ball speed increases with each hit, angle varies by hit position
5. **Complete UI Flow**: Score display, menu system, and game over conditions
6. **Advanced Input**: State-dependent input handling with continuous movement

## How to Build and Run

### From Project Root

```bash
# Build the entire project (includes examples)
mkdir build && cd build
cmake ..
make

# Run the pong example
./examples/pong/pong_game
```

### From Example Directory

```bash
# If you've already built the main project
cd examples/pong
../../build/examples/pong/pong_game
```

## What You'll See

When you run the example, you'll experience:

- **Menu Screen**: Title and instructions with game controls
- **Classic Pong Gameplay**: Player paddle (left) vs AI paddle (right)
- **Real-time Physics**: Ball bouncing with realistic angles and increasing speed
- **Score System**: First player to 5 points wins
- **AI Opponent**: Computer paddle that predicts ball movement
- **Pause Functionality**: Game can be paused and resumed
- **Game Over Screen**: Win/lose screen with option to restart

## Controls

### Menu
- **SPACE**: Start new game

### During Gameplay
- **W**: Move player paddle up
- **S**: Move player paddle down
- **SPACE**: Serve ball (when ball is stopped)
- **P**: Pause/resume game
- **F11**: Toggle fullscreen
- **R**: Reset game to menu
- **ESC**: Quit game

### Game Over
- **R**: Start new game
- **ESC**: Quit game

## Code Structure

```
pong/
├── main.cpp          # Entry point with comprehensive documentation
├── PongGame.h         # Game class declaration with state management
├── PongGame.cpp       # Game implementation with physics and AI
├── CMakeLists.txt     # Build configuration
└── README.md          # This file
```

### Key Files

- **`main.cpp`**: Entry point with detailed framework learning notes
- **`PongGame.h/cpp`**: Complete game implementation showing advanced framework usage

## Learning Objectives

After studying this example, you should understand:

1. **State Management**: How to implement game states and clean transitions
2. **Collision Detection**: AABB collision and physics response calculations
3. **AI Programming**: Predictive movement and difficulty balancing
4. **Game Physics**: Velocity-based movement with realistic ball behavior
5. **Input Systems**: Advanced input handling for real-time gameplay
6. **Game Flow**: Complete game lifecycle from menu to game over

## Game Mechanics

### Ball Physics
- **Serving**: Ball starts from center, direction randomized
- **Speed**: Increases slightly with each paddle hit (capped at 2x base speed)
- **Angles**: Reflection angle varies based on where ball hits paddle
- **Boundaries**: Ball bounces off top and bottom walls

### AI Behavior
- **Prediction**: AI calculates where ball will be when it reaches paddle
- **Speed**: Slightly slower than player for balanced difficulty
- **Dead Zone**: Small area where AI won't move to prevent jittering
- **Adaptation**: Responds to ball velocity and trajectory

### Scoring
- **Win Condition**: First to 5 points wins
- **Goal Detection**: Ball passing left/right screen boundaries
- **Reset**: Ball returns to center after each goal

## Next Steps

Once you understand this Pong example, try:

1. **Modify AI Difficulty**: Change AI speed or prediction accuracy
2. **Add Power-ups**: Implement speed boosts or paddle size changes
3. **Enhanced Graphics**: Add particle effects or trail rendering
4. **Sound Effects**: Integrate audio for hits, scores, and menu sounds
5. **Multi-player**: Replace AI with second player controls
6. **Progress to Snake**: Try the more complex `examples/snake/` example

## Framework Concepts Demonstrated

### Advanced Game Loop
```cpp
// State-based update logic
switch (currentState_) {
    case GameState::MENU:
        updateMenu(deltaTime);
        break;
    case GameState::PLAYING:
        updatePlaying(deltaTime);
        break;
    // ... other states
}
```

### Collision Detection
```cpp
bool ballPaddleCollision(const Ball& ball, const Paddle& paddle) {
    return (ball.position.x - ball.radius <= paddle.rect.x + paddle.rect.width &&
            ball.position.x + ball.radius >= paddle.rect.x &&
            ball.position.y - ball.radius <= paddle.rect.y + paddle.rect.height &&
            ball.position.y + ball.radius >= paddle.rect.y);
}
```

### AI Implementation
```cpp
// Predictive AI movement
if (ball_.velocity.x > 0) {
    float timeToReach = (aiPaddle_.rect.x - ball_.position.x) / ball_.velocity.x;
    targetY = ball_.position.y + ball_.velocity.y * timeToReach;
}
```

### State Management
```cpp
enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    PAUSED
};
```

This Pong example provides a solid foundation for understanding intermediate game development concepts and serves as a stepping stone to more complex game implementations using the framework.