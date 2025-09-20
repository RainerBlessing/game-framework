#ifndef EXAMPLES_SNAKE_SNAKEGAME_H
#define EXAMPLES_SNAKE_SNAKEGAME_H

#include "../../framework/core/Game.h"
#include "../../framework/rendering/IRenderer.h"
#include "../../framework/core/Vector2.h"
#include <vector>
#include <deque>

/**
 * @brief Snake Game Example
 *
 * This advanced example demonstrates sophisticated framework usage:
 * - Grid-based movement and collision detection
 * - Complex game state management with multiple scenes
 * - Dynamic object management (growing snake, spawning food)
 * - High score tracking and persistence
 * - Advanced UI with different game states
 *
 * Controls:
 * - Arrow Keys/WASD: Move snake
 * - SPACE: Start game / Restart
 * - P: Pause/Resume
 * - F11: Toggle fullscreen
 * - ESC: Quit
 */
class SnakeGame : public framework::Game {
public:
    /**
     * @brief Constructor
     */
    SnakeGame();

    /**
     * @brief Destructor
     */
    virtual ~SnakeGame();

protected:
    // Override framework::Game virtual methods
    bool onInitialize() override;
    void onUpdate(float deltaTime) override;
    void onRender() override;
    bool onHandleEvent(void* event) override;
    void onCleanup() override;
    void onResize(int width, int height) override;
    void onFocusChanged(bool hasFocus) override;

private:
    // Game configuration
    framework::GameConfig createGameConfig();

    // Game state
    enum class GameState {
        MENU,
        PLAYING,
        GAME_OVER,
        PAUSED,
        HIGH_SCORES
    };

    GameState currentState_;
    int score_;
    int highScore_;
    int level_;
    float gameSpeed_;
    float moveTimer_;
    float moveInterval_;

    // Grid system
    static const int GRID_WIDTH = 25;
    static const int GRID_HEIGHT = 20;
    static const int CELL_SIZE = 20;

    struct GridPos {
        int x, y;
        GridPos(int x = 0, int y = 0) : x(x), y(y) {}
        bool operator==(const GridPos& other) const { return x == other.x && y == other.y; }
        bool operator!=(const GridPos& other) const { return !(*this == other); }
    };

    // Snake system
    enum class Direction {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

    std::deque<GridPos> snake_;
    Direction currentDirection_;
    Direction nextDirection_;
    bool directionChanged_;

    // Food system
    GridPos food_;
    bool foodExists_;
    float foodSpawnTimer_;
    int foodValue_;

    // Game logic methods
    void initializeGame();
    void updateMenu(float deltaTime);
    void updatePlaying(float deltaTime);
    void updateGameOver(float deltaTime);
    void updatePaused(float deltaTime);
    void updateHighScores(float deltaTime);

    void renderMenu();
    void renderPlaying();
    void renderGameOver();
    void renderPaused();
    void renderHighScores();

    // Snake mechanics
    void resetSnake();
    void moveSnake();
    void growSnake();
    bool checkSnakeCollision();
    bool checkFoodCollision();
    void changeDirection(Direction newDirection);

    // Food mechanics
    void spawnFood();
    void removeFood();
    bool isValidFoodPosition(const GridPos& pos);

    // Grid utilities
    GridPos screenToGrid(int screenX, int screenY);
    framework::Rect gridToScreen(const GridPos& gridPos);
    bool isValidGridPosition(const GridPos& pos);

    // Input processing
    void processInput();
    void handleMenuInput(const framework::InputEvent& event);
    void handlePlayingInput(const framework::InputEvent& event);
    void handleGameOverInput(const framework::InputEvent& event);

    // Game flow
    void startNewGame();
    void pauseGame();
    void resumeGame();
    void gameOver();
    void nextLevel();

    // Score and persistence
    void updateScore(int points);
    void loadHighScore();
    void saveHighScore();

    // Rendering helpers
    void drawGrid();
    void drawSnake();
    void drawFood();
    void drawUI();
    void drawScore();
    void drawLevel();

    // Text rendering (using bitmap font from Pong)
    void drawLetter(char letter, int x, int y, const framework::Color& color);
    void drawText(const std::string& text, int x, int y, const framework::Color& color);
    void drawCenterText(const std::string& text, int y, const framework::Color& color);
    void drawNumber(int number, int x, int y, const framework::Color& color);

    // Input state
    bool upPressed_;
    bool downPressed_;
    bool leftPressed_;
    bool rightPressed_;
    bool spacePressed_;

    // Visual effects
    float flashTimer_;
    bool gameOverFlash_;

    // Game statistics
    int applesEaten_;
    float totalPlayTime_;
    int gamesPlayed_;
};

#endif // EXAMPLES_SNAKE_SNAKEGAME_H