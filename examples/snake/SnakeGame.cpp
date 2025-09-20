#include "SnakeGame.h"
#include "../../framework/input/InputEvent.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <SDL2/SDL.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SnakeGame::SnakeGame()
    : framework::Game(createGameConfig()),
      currentState_(GameState::MENU),
      score_(0),
      highScore_(0),
      level_(1),
      gameSpeed_(1.0f),
      moveTimer_(0.0f),
      moveInterval_(0.3f),
      currentDirection_(Direction::RIGHT),
      nextDirection_(Direction::RIGHT),
      directionChanged_(false),
      foodExists_(false),
      foodSpawnTimer_(0.0f),
      foodValue_(10),
      upPressed_(false),
      downPressed_(false),
      leftPressed_(false),
      rightPressed_(false),
      spacePressed_(false),
      flashTimer_(0.0f),
      gameOverFlash_(false),
      applesEaten_(0),
      totalPlayTime_(0.0f),
      gamesPlayed_(0) {
}

SnakeGame::~SnakeGame() {
    // Destructor - cleanup handled by onCleanup()
}

bool SnakeGame::onInitialize() {
    std::cout << "=== Snake Game Example ===" << std::endl;
    std::cout << "Initializing snake game..." << std::endl;

    // Print game information
    std::cout << "Window size: " << getConfig().windowWidth << "x" << getConfig().windowHeight << std::endl;
    std::cout << "Grid size: " << GRID_WIDTH << "x" << GRID_HEIGHT << std::endl;
    std::cout << "Cell size: " << CELL_SIZE << "px" << std::endl;

    // Initialize random seed
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Load high score
    loadHighScore();

    // Initialize game
    initializeGame();

    std::cout << "Snake game initialized successfully!" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  Arrow Keys/WASD - Move snake" << std::endl;
    std::cout << "  SPACE - Start game / Restart" << std::endl;
    std::cout << "  P - Pause/Resume" << std::endl;
    std::cout << "  F11 - Toggle fullscreen" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;

    return true;
}

void SnakeGame::onUpdate(float deltaTime) {
    // Process input first
    processInput();

    // Update timers
    flashTimer_ += deltaTime;
    totalPlayTime_ += deltaTime;

    // Update based on current state
    switch (currentState_) {
        case GameState::MENU:
            updateMenu(deltaTime);
            break;
        case GameState::PLAYING:
            updatePlaying(deltaTime);
            break;
        case GameState::GAME_OVER:
            updateGameOver(deltaTime);
            break;
        case GameState::PAUSED:
            updatePaused(deltaTime);
            break;
        case GameState::HIGH_SCORES:
            updateHighScores(deltaTime);
            break;
    }
}

void SnakeGame::onRender() {
    framework::IRenderer* renderer = getRenderer();
    if (!renderer) {
        return;
    }

    // Clear screen with dark green background
    renderer->clear(framework::Color(20, 40, 20));

    // Render based on current state
    switch (currentState_) {
        case GameState::MENU:
            renderMenu();
            break;
        case GameState::PLAYING:
            renderPlaying();
            break;
        case GameState::GAME_OVER:
            renderGameOver();
            break;
        case GameState::PAUSED:
            renderPaused();
            break;
        case GameState::HIGH_SCORES:
            renderHighScores();
            break;
    }
}

bool SnakeGame::onHandleEvent(void* event) {
    // Let the framework handle basic events
    return false;
}

void SnakeGame::onCleanup() {
    std::cout << "Cleaning up snake game..." << std::endl;
    std::cout << "Games played: " << gamesPlayed_ << std::endl;
    std::cout << "Total apples eaten: " << applesEaten_ << std::endl;
    std::cout << "High score: " << highScore_ << std::endl;
    std::cout << "Thanks for playing Snake!" << std::endl;

    // Save high score
    saveHighScore();
}

void SnakeGame::onResize(int width, int height) {
    std::cout << "Snake window resized to: " << width << "x" << height << std::endl;
}

void SnakeGame::onFocusChanged(bool hasFocus) {
    if (hasFocus) {
        std::cout << "Snake window gained focus" << std::endl;
        if (currentState_ == GameState::PLAYING) {
            // Don't auto-resume, let player resume manually
        }
    } else {
        std::cout << "Snake window lost focus" << std::endl;
        if (currentState_ == GameState::PLAYING) {
            pauseGame();
        }
    }
}

framework::GameConfig SnakeGame::createGameConfig() {
    framework::GameConfig config;

    // Window settings - sized for grid
    config.title = "Snake Game Example";
    config.windowWidth = GRID_WIDTH * CELL_SIZE + 200; // Extra space for UI
    config.windowHeight = GRID_HEIGHT * CELL_SIZE + 100;

    // Performance settings
    config.targetFPS = 60;
    config.vsyncEnabled = true;

    // Window behavior
    config.fullscreen = false;
    config.resizable = true;

    // File paths
    config.configFile = "snake_game.conf";
    config.assetsPath = "assets";

    return config;
}

void SnakeGame::initializeGame() {
    score_ = 0;
    level_ = 1;
    gameSpeed_ = 1.0f;
    moveTimer_ = 0.0f;
    moveInterval_ = 0.3f;
    currentDirection_ = Direction::RIGHT;
    nextDirection_ = Direction::RIGHT;
    directionChanged_ = false;
    foodExists_ = false;
    foodSpawnTimer_ = 0.0f;
    gameOverFlash_ = false;

    resetSnake();
    spawnFood();
}

void SnakeGame::updateMenu(float deltaTime) {
    // Simple menu - wait for input
}

void SnakeGame::updatePlaying(float deltaTime) {
    // Update move timer
    moveTimer_ += deltaTime;

    // Calculate current move interval based on level
    float currentInterval = moveInterval_ / (1.0f + (level_ - 1) * 0.1f);

    if (moveTimer_ >= currentInterval) {
        moveTimer_ = 0.0f;

        // Apply direction change if one is queued
        if (directionChanged_) {
            currentDirection_ = nextDirection_;
            directionChanged_ = false;
        }

        // Move snake
        moveSnake();

        // Check collisions
        if (checkSnakeCollision()) {
            gameOver();
            return;
        }

        // Check food collision
        if (checkFoodCollision()) {
            growSnake();
            updateScore(foodValue_ * level_);
            applesEaten_++;
            removeFood();

            // Check for level up (every 5 apples)
            if (applesEaten_ % 5 == 0) {
                nextLevel();
            }

            // Spawn new food
            spawnFood();
        }
    }

    // Update food spawn timer (in case food fails to spawn)
    foodSpawnTimer_ += deltaTime;
    if (!foodExists_ && foodSpawnTimer_ > 2.0f) {
        spawnFood();
        foodSpawnTimer_ = 0.0f;
    }
}

void SnakeGame::updateGameOver(float deltaTime) {
    // Handle game over flash effect
    if (fmod(flashTimer_, 0.5f) < 0.25f) {
        gameOverFlash_ = true;
    } else {
        gameOverFlash_ = false;
    }
}

void SnakeGame::updatePaused(float deltaTime) {
    // Game is paused, no updates needed
}

void SnakeGame::updateHighScores(float deltaTime) {
    // Display high scores
}

void SnakeGame::renderMenu() {
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Draw title
    drawCenterText("SNAKE", windowHeight / 4, framework::Color::Green());

    // Draw instructions
    drawCenterText("ARROW KEYS OR WASD TO MOVE", windowHeight / 2 - 60, framework::Color::White());
    drawCenterText("EAT APPLES TO GROW", windowHeight / 2 - 30, framework::Color::White());
    drawCenterText("AVOID WALLS AND YOURSELF", windowHeight / 2, framework::Color::White());

    // Flashing start instruction
    if (fmod(flashTimer_, 1.0f) < 0.6f) {
        drawCenterText("PRESS SPACE TO START", windowHeight / 2 + 60, framework::Color::Green());
    }

    // Show high score
    if (highScore_ > 0) {
        drawCenterText("HIGH SCORE", windowHeight - 80, framework::Color(200, 200, 0));
        drawNumber(highScore_, windowWidth / 2 - 20, windowHeight - 50, framework::Color::Yellow());
    }
}

void SnakeGame::renderPlaying() {
    drawGrid();
    drawFood();
    drawSnake();
    drawUI();
}

void SnakeGame::renderGameOver() {
    // Render game with flash effect
    if (!gameOverFlash_) {
        drawGrid();
        drawFood();
        drawSnake();
    }

    // Draw overlay
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    framework::Rect overlay(0, 0, windowWidth, windowHeight);
    renderer->drawRect(overlay, framework::Color(0, 0, 0, 150));

    // Draw game over text
    drawCenterText("GAME OVER", windowHeight / 2 - 40, framework::Color::Red());

    // Draw final score
    drawCenterText("SCORE", windowHeight / 2, framework::Color::White());
    drawNumber(score_, windowWidth / 2 - 20, windowHeight / 2 + 20, framework::Color::White());

    // New high score?
    if (score_ >= highScore_) {
        drawCenterText("NEW HIGH SCORE", windowHeight / 2 + 50, framework::Color::Yellow());
    }

    // Restart instruction
    if (fmod(flashTimer_, 1.5f) < 0.75f) {
        drawCenterText("PRESS SPACE TO RESTART", windowHeight / 2 + 90, framework::Color::Green());
    }
}

void SnakeGame::renderPaused() {
    // Render game faded
    drawGrid();
    drawFood();
    drawSnake();
    drawUI();

    // Draw pause overlay
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    framework::Rect overlay(0, 0, windowWidth, windowHeight);
    renderer->drawRect(overlay, framework::Color(0, 0, 0, 180));

    drawCenterText("PAUSED", windowHeight / 2 - 20, framework::Color::White());

    if (fmod(flashTimer_, 1.0f) < 0.6f) {
        drawCenterText("PRESS P TO RESUME", windowHeight / 2 + 20, framework::Color::Green());
    }
}

void SnakeGame::renderHighScores() {
    int windowHeight = getConfig().windowHeight;

    drawCenterText("HIGH SCORES", windowHeight / 4, framework::Color::Yellow());
    drawCenterText("NOT IMPLEMENTED YET", windowHeight / 2, framework::Color::White());

    if (fmod(flashTimer_, 1.0f) < 0.6f) {
        drawCenterText("PRESS ESC TO RETURN", windowHeight / 2 + 60, framework::Color::Green());
    }
}

void SnakeGame::resetSnake() {
    snake_.clear();

    // Start with 3 segments in the middle of the grid
    int startX = GRID_WIDTH / 2;
    int startY = GRID_HEIGHT / 2;

    snake_.push_back(GridPos(startX, startY));
    snake_.push_back(GridPos(startX - 1, startY));
    snake_.push_back(GridPos(startX - 2, startY));

    currentDirection_ = Direction::RIGHT;
    nextDirection_ = Direction::RIGHT;
    directionChanged_ = false;
}

void SnakeGame::moveSnake() {
    if (snake_.empty()) return;

    GridPos head = snake_.front();
    GridPos newHead = head;

    // Calculate new head position based on direction
    switch (currentDirection_) {
        case Direction::UP:
            newHead.y--;
            break;
        case Direction::DOWN:
            newHead.y++;
            break;
        case Direction::LEFT:
            newHead.x--;
            break;
        case Direction::RIGHT:
            newHead.x++;
            break;
    }

    // Add new head
    snake_.push_front(newHead);

    // Remove tail (unless we just ate food)
    snake_.pop_back();
}

void SnakeGame::growSnake() {
    if (snake_.empty()) return;

    // Add segment at current tail position
    GridPos tail = snake_.back();
    snake_.push_back(tail);
}

bool SnakeGame::checkSnakeCollision() {
    if (snake_.empty()) return false;

    GridPos head = snake_.front();

    // Check wall collision
    if (!isValidGridPosition(head)) {
        return true;
    }

    // Check self collision
    for (size_t i = 1; i < snake_.size(); i++) {
        if (snake_[i] == head) {
            return true;
        }
    }

    return false;
}

bool SnakeGame::checkFoodCollision() {
    if (snake_.empty() || !foodExists_) return false;

    return snake_.front() == food_;
}

void SnakeGame::changeDirection(Direction newDirection) {
    // Prevent immediate reversal
    if ((currentDirection_ == Direction::UP && newDirection == Direction::DOWN) ||
        (currentDirection_ == Direction::DOWN && newDirection == Direction::UP) ||
        (currentDirection_ == Direction::LEFT && newDirection == Direction::RIGHT) ||
        (currentDirection_ == Direction::RIGHT && newDirection == Direction::LEFT)) {
        return;
    }

    // Queue direction change for next move
    nextDirection_ = newDirection;
    directionChanged_ = true;
}

void SnakeGame::spawnFood() {
    if (foodExists_) return;

    int attempts = 0;
    const int maxAttempts = 100;

    do {
        food_.x = rand() % GRID_WIDTH;
        food_.y = rand() % GRID_HEIGHT;
        attempts++;
    } while (!isValidFoodPosition(food_) && attempts < maxAttempts);

    if (attempts < maxAttempts) {
        foodExists_ = true;
        foodSpawnTimer_ = 0.0f;
    }
}

void SnakeGame::removeFood() {
    foodExists_ = false;
}

bool SnakeGame::isValidFoodPosition(const GridPos& pos) {
    // Check if position is occupied by snake
    for (const auto& segment : snake_) {
        if (segment == pos) {
            return false;
        }
    }
    return isValidGridPosition(pos);
}

SnakeGame::GridPos SnakeGame::screenToGrid(int screenX, int screenY) {
    return GridPos(screenX / CELL_SIZE, screenY / CELL_SIZE);
}

framework::Rect SnakeGame::gridToScreen(const GridPos& gridPos) {
    return framework::Rect(
        gridPos.x * CELL_SIZE,
        gridPos.y * CELL_SIZE,
        CELL_SIZE,
        CELL_SIZE
    );
}

bool SnakeGame::isValidGridPosition(const GridPos& pos) {
    return pos.x >= 0 && pos.x < GRID_WIDTH && pos.y >= 0 && pos.y < GRID_HEIGHT;
}

void SnakeGame::processInput() {
    framework::InputManager* inputManager = getInputManager();
    if (!inputManager) {
        return;
    }

    framework::InputEvent event;
    while (inputManager->getNextEvent(event)) {
        switch (currentState_) {
            case GameState::MENU:
                handleMenuInput(event);
                break;
            case GameState::PLAYING:
                handlePlayingInput(event);
                break;
            case GameState::GAME_OVER:
                handleGameOverInput(event);
                break;
            case GameState::PAUSED:
                handlePlayingInput(event); // Same as playing for pause toggle
                break;
            case GameState::HIGH_SCORES:
                if (event.type == framework::InputEventType::KEY_DOWN && event.keyCode == SDL_SCANCODE_ESCAPE) {
                    currentState_ = GameState::MENU;
                }
                break;
        }

        // Handle common inputs
        if (event.type == framework::InputEventType::KEY_DOWN) {
            if (event.keyCode == SDL_SCANCODE_ESCAPE) {
                if (currentState_ == GameState::MENU) {
                    std::cout << "ESC pressed - quitting game" << std::endl;
                    quit();
                } else {
                    currentState_ = GameState::MENU;
                }
            } else if (event.keyCode == SDL_SCANCODE_F11) {
                // Toggle fullscreen
                framework::GameConfig config = getConfig();
                config.fullscreen = !config.fullscreen;
                setConfig(config);
                setFullscreen(config.fullscreen);
                std::cout << "Fullscreen " << (config.fullscreen ? "enabled" : "disabled") << std::endl;
            }
        }

        if (event.type == framework::InputEventType::QUIT) {
            std::cout << "Quit event received" << std::endl;
            quit();
        }
    }
}

void SnakeGame::handleMenuInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        if (event.keyCode == SDL_SCANCODE_SPACE) {
            startNewGame();
        }
    }
}

void SnakeGame::handlePlayingInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        switch (event.keyCode) {
            case SDL_SCANCODE_UP:
            case SDL_SCANCODE_W:
                changeDirection(Direction::UP);
                break;
            case SDL_SCANCODE_DOWN:
            case SDL_SCANCODE_S:
                changeDirection(Direction::DOWN);
                break;
            case SDL_SCANCODE_LEFT:
            case SDL_SCANCODE_A:
                changeDirection(Direction::LEFT);
                break;
            case SDL_SCANCODE_RIGHT:
            case SDL_SCANCODE_D:
                changeDirection(Direction::RIGHT);
                break;
            case SDL_SCANCODE_P:
                if (currentState_ == GameState::PLAYING) {
                    pauseGame();
                } else if (currentState_ == GameState::PAUSED) {
                    resumeGame();
                }
                break;
        }
    }
}

void SnakeGame::handleGameOverInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        if (event.keyCode == SDL_SCANCODE_SPACE) {
            startNewGame();
        }
    }
}

void SnakeGame::startNewGame() {
    std::cout << "Starting new snake game..." << std::endl;
    gamesPlayed_++;
    currentState_ = GameState::PLAYING;
    initializeGame();
}

void SnakeGame::pauseGame() {
    if (currentState_ == GameState::PLAYING) {
        currentState_ = GameState::PAUSED;
        std::cout << "Snake game paused" << std::endl;
    }
}

void SnakeGame::resumeGame() {
    if (currentState_ == GameState::PAUSED) {
        currentState_ = GameState::PLAYING;
        std::cout << "Snake game resumed" << std::endl;
    }
}

void SnakeGame::gameOver() {
    std::cout << "Game Over! Final score: " << score_ << std::endl;

    if (score_ > highScore_) {
        highScore_ = score_;
        std::cout << "New high score!" << std::endl;
    }

    currentState_ = GameState::GAME_OVER;
    flashTimer_ = 0.0f;
}

void SnakeGame::nextLevel() {
    level_++;
    std::cout << "Level up! Now level " << level_ << std::endl;

    // Increase game speed slightly
    gameSpeed_ *= 1.1f;
}

void SnakeGame::updateScore(int points) {
    score_ += points;
}

void SnakeGame::loadHighScore() {
    std::ifstream file("snake_highscore.txt");
    if (file.is_open()) {
        file >> highScore_;
        file.close();
        std::cout << "Loaded high score: " << highScore_ << std::endl;
    } else {
        highScore_ = 0;
    }
}

void SnakeGame::saveHighScore() {
    std::ofstream file("snake_highscore.txt");
    if (file.is_open()) {
        file << highScore_;
        file.close();
        std::cout << "Saved high score: " << highScore_ << std::endl;
    }
}

void SnakeGame::drawGrid() {
    framework::IRenderer* renderer = getRenderer();

    // Draw grid background
    framework::Rect gameArea(0, 0, GRID_WIDTH * CELL_SIZE, GRID_HEIGHT * CELL_SIZE);
    renderer->drawRect(gameArea, framework::Color(10, 30, 10));

    // Draw grid lines
    for (int x = 0; x <= GRID_WIDTH; x++) {
        int lineX = x * CELL_SIZE;
        for (int y = 0; y < GRID_HEIGHT * CELL_SIZE; y += 2) {
            renderer->drawRect(framework::Rect(lineX, y, 1, 1), framework::Color(30, 60, 30));
        }
    }

    for (int y = 0; y <= GRID_HEIGHT; y++) {
        int lineY = y * CELL_SIZE;
        for (int x = 0; x < GRID_WIDTH * CELL_SIZE; x += 2) {
            renderer->drawRect(framework::Rect(x, lineY, 1, 1), framework::Color(30, 60, 30));
        }
    }
}

void SnakeGame::drawSnake() {
    framework::IRenderer* renderer = getRenderer();

    for (size_t i = 0; i < snake_.size(); i++) {
        framework::Rect segmentRect = gridToScreen(snake_[i]);

        // Head is brighter green
        if (i == 0) {
            renderer->drawRect(segmentRect, framework::Color::Green());
            // Draw eyes
            renderer->drawRect(framework::Rect(segmentRect.x + 4, segmentRect.y + 4, 3, 3), framework::Color::Black());
            renderer->drawRect(framework::Rect(segmentRect.x + 13, segmentRect.y + 4, 3, 3), framework::Color::Black());
        } else {
            // Body segments are darker green
            renderer->drawRect(segmentRect, framework::Color(0, 150, 0));
        }

        // Draw border around each segment
        renderer->drawRect(framework::Rect(segmentRect.x, segmentRect.y, segmentRect.width, 1), framework::Color(0, 100, 0));
        renderer->drawRect(framework::Rect(segmentRect.x, segmentRect.y, 1, segmentRect.height), framework::Color(0, 100, 0));
        renderer->drawRect(framework::Rect(segmentRect.x + segmentRect.width - 1, segmentRect.y, 1, segmentRect.height), framework::Color(0, 100, 0));
        renderer->drawRect(framework::Rect(segmentRect.x, segmentRect.y + segmentRect.height - 1, segmentRect.width, 1), framework::Color(0, 100, 0));
    }
}

void SnakeGame::drawFood() {
    if (!foodExists_) return;

    framework::IRenderer* renderer = getRenderer();
    framework::Rect foodRect = gridToScreen(food_);

    // Draw apple as red circle approximation
    renderer->drawRect(foodRect, framework::Color::Red());

    // Draw apple details
    renderer->drawRect(framework::Rect(foodRect.x + 2, foodRect.y + 2, foodRect.width - 4, foodRect.height - 4), framework::Color(200, 0, 0));
    renderer->drawRect(framework::Rect(foodRect.x + 4, foodRect.y + 4, foodRect.width - 8, foodRect.height - 8), framework::Color(255, 100, 100));

    // Apple stem
    renderer->drawRect(framework::Rect(foodRect.x + foodRect.width / 2, foodRect.y, 2, 4), framework::Color(100, 50, 0));
}

void SnakeGame::drawUI() {
    int gameAreaWidth = GRID_WIDTH * CELL_SIZE;

    // Draw score
    drawText("SCORE", gameAreaWidth + 20, 20, framework::Color::White());
    drawNumber(score_, gameAreaWidth + 20, 40, framework::Color::Yellow());

    // Draw level
    drawText("LEVEL", gameAreaWidth + 20, 80, framework::Color::White());
    drawNumber(level_, gameAreaWidth + 20, 100, framework::Color::Green());

    // Draw length
    drawText("LENGTH", gameAreaWidth + 20, 140, framework::Color::White());
    drawNumber(static_cast<int>(snake_.size()), gameAreaWidth + 20, 160, framework::Color::Blue());

    // Draw high score
    if (highScore_ > 0) {
        drawText("HIGH", gameAreaWidth + 20, 200, framework::Color::White());
        drawNumber(highScore_, gameAreaWidth + 20, 220, framework::Color::Yellow());
    }
}

// Complete bitmap font implementation for Snake game
void SnakeGame::drawLetter(char letter, int x, int y, const framework::Color& color) {
    framework::IRenderer* renderer = getRenderer();
    const int pixelSize = 2;

    // Complete bitmap font - each letter is defined as a pattern
    switch (letter) {
        case 'A':
            // A shape
            for (int i = 2; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 2; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            break;
        case 'B':
            // B shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            break;
        case 'C':
            // C shape
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            break;
        case 'D':
            // D shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 3; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 3; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 6, y + i * pixelSize, pixelSize, pixelSize), color);
            break;
        case 'E':
            // E shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'F':
            // F shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            break;
        case 'G':
            // G shape
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 8, pixelSize, pixelSize), color);
            break;
        case 'H':
            // H shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            break;
        case 'I':
            // I shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'K':
            // K shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 14, pixelSize, pixelSize), color);
            break;
        case 'L':
            // L shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'M':
            // M shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 2, pixelSize, pixelSize), color);
            break;
        case 'N':
            // N shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 6, pixelSize, pixelSize), color);
            break;
        case 'O':
            // O shape
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'P':
            // P shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 4, pixelSize, pixelSize), color);
            break;
        case 'R':
            // R shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 14, pixelSize, pixelSize), color);
            break;
        case 'S':
            // S shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 4, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'T':
            // T shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 8; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            break;
        case 'U':
            // U shape
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'V':
            // V shape
            for (int i = 0; i < 6; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 6; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 14, pixelSize, pixelSize), color);
            break;
        case 'W':
            // W shape
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 12, pixelSize, pixelSize), color);
            break;
        case 'Y':
            // Y shape
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 6, pixelSize, pixelSize), color);
            for (int i = 4; i < 8; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            break;
        case '0':
            // 0 shape (like O)
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '1':
            // 1 shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '2':
            // 2 shape
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 12, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '3':
            // 3 shape
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 4, pixelSize, pixelSize), color);
            for (int i = 2; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '4':
            // 4 shape
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            break;
        case '5':
            // 5 shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x, y + 4, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '6':
            // 6 shape
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 4; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '7':
            // 7 shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 6, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 8, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 10, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 14, pixelSize, pixelSize), color);
            break;
        case '8':
            // 8 shape
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case '9':
            // 9 shape
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case ' ':
            // Space - do nothing
            break;
        default:
            // Unknown character - draw a small rectangle
            renderer->drawRect(framework::Rect(x + 2, y + 6, 4, 4), color);
            break;
    }
}

void SnakeGame::drawText(const std::string& text, int x, int y, const framework::Color& color) {
    const int letterSpacing = 14;
    for (size_t i = 0; i < text.length(); i++) {
        drawLetter(std::toupper(text[i]), x + i * letterSpacing, y, color);
    }
}

void SnakeGame::drawCenterText(const std::string& text, int y, const framework::Color& color) {
    int windowWidth = getConfig().windowWidth;
    int textWidth = text.length() * 14;
    int startX = (windowWidth - textWidth) / 2;
    drawText(text, startX, y, color);
}

void SnakeGame::drawNumber(int number, int x, int y, const framework::Color& color) {
    std::string numberStr = std::to_string(number);
    drawText(numberStr, x, y, color);
}