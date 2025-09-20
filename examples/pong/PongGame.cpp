#include "PongGame.h"
#include "../../framework/input/InputEvent.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <SDL2/SDL.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Define static constants
const float BALL_SPEED = 250.0f;

PongGame::PongGame()
    : framework::Game(createGameConfig()),
      currentState_(GameState::MENU),
      gameStarted_(false),
      playerScore_(0),
      aiScore_(0),
      gameSpeed_(1.0f),
      upPressed_(false),
      downPressed_(false),
      spacePressed_(false),
      pausePressed_(false) {
}

PongGame::~PongGame() {
    // Destructor - cleanup handled by onCleanup()
}

bool PongGame::onInitialize() {
    std::cout << "=== Pong Game Example ===" << std::endl;
    std::cout << "Initializing pong game..." << std::endl;

    // Print game information
    std::cout << "Window size: " << getConfig().windowWidth << "x" << getConfig().windowHeight << std::endl;
    std::cout << "Target FPS: " << getConfig().targetFPS << std::endl;

    // Initialize game
    initializeGame();

    std::cout << "Pong game initialized successfully!" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  W/S - Move player paddle" << std::endl;
    std::cout << "  SPACE - Serve ball / Select" << std::endl;
    std::cout << "  P - Pause game" << std::endl;
    std::cout << "  F11 - Toggle fullscreen" << std::endl;
    std::cout << "  R - Reset game" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;

    return true;
}

void PongGame::onUpdate(float deltaTime) {
    // Process input first
    processInput();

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
    }
}

void PongGame::onRender() {
    framework::IRenderer* renderer = getRenderer();
    if (!renderer) {
        return;
    }

    // Clear screen with dark blue background
    renderer->clear(framework::Color(20, 30, 50));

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
    }
}

bool PongGame::onHandleEvent(void* event) {
    // Let the framework handle basic events
    return false;
}

void PongGame::onCleanup() {
    std::cout << "Cleaning up pong game..." << std::endl;
    std::cout << "Final score - Player: " << playerScore_ << ", AI: " << aiScore_ << std::endl;
    std::cout << "Thanks for playing Pong!" << std::endl;
}

void PongGame::onResize(int width, int height) {
    std::cout << "Pong window resized to: " << width << "x" << height << std::endl;

    // Reinitialize game objects for new window size
    initializeGame();
}

void PongGame::onFocusChanged(bool hasFocus) {
    if (hasFocus) {
        std::cout << "Pong window gained focus" << std::endl;
        if (currentState_ == GameState::PLAYING && pausePressed_) {
            resumeGame();
        }
    } else {
        std::cout << "Pong window lost focus" << std::endl;
        if (currentState_ == GameState::PLAYING) {
            pauseGame();
        }
    }
}

framework::GameConfig PongGame::createGameConfig() {
    framework::GameConfig config;

    // Window settings
    config.title = "Pong Game Example";
    config.windowWidth = 800;
    config.windowHeight = 600;

    // Performance settings
    config.targetFPS = 60;
    config.vsyncEnabled = true;

    // Window behavior
    config.fullscreen = false;
    config.resizable = true;

    // File paths
    config.configFile = "pong_game.conf";
    config.assetsPath = "assets";

    return config;
}

void PongGame::initializeGame() {
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Initialize player paddle (left side)
    playerPaddle_.rect = framework::Rect(
        30,                                    // x
        (windowHeight - PADDLE_HEIGHT) / 2,   // y (centered)
        PADDLE_WIDTH,                          // width
        PADDLE_HEIGHT                          // height
    );

    // Initialize AI paddle (right side)
    aiPaddle_.rect = framework::Rect(
        windowWidth - 30 - PADDLE_WIDTH,      // x
        (windowHeight - PADDLE_HEIGHT) / 2,   // y (centered)
        PADDLE_WIDTH,                          // width
        PADDLE_HEIGHT                          // height
    );

    // Initialize ball
    ball_.position = framework::Vector2(
        windowWidth / 2.0f,
        windowHeight / 2.0f
    );
    ball_.velocity = framework::Vector2(0.0f, 0.0f);
    ball_.active = false;

    // Reset scores if starting new game
    if (!gameStarted_) {
        playerScore_ = 0;
        aiScore_ = 0;
    }

    gameSpeed_ = 1.0f;
}

void PongGame::updateMenu(float deltaTime) {
    // Simple menu - just wait for space to start
}

void PongGame::updatePlaying(float deltaTime) {
    // Update game speed slightly over time
    gameSpeed_ += deltaTime * 0.01f;
    gameSpeed_ = std::min(gameSpeed_, 1.5f);

    // Update game objects
    updatePlayerPaddle(deltaTime);
    updateAIPaddle(deltaTime);
    updateBall(deltaTime);

    // Check for collisions and goals
    checkCollisions();
    checkGoals();

    // Check for game over
    if (playerScore_ >= WINNING_SCORE || aiScore_ >= WINNING_SCORE) {
        currentState_ = GameState::GAME_OVER;
    }
}

void PongGame::updateGameOver(float deltaTime) {
    // Wait for input to restart or quit
}

void PongGame::updatePaused(float deltaTime) {
    // Game is paused, no updates needed
}

void PongGame::renderMenu() {
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Draw animated center line (dashed effect)
    int dashHeight = 30;
    int dashGap = 20;
    for (int y = 0; y < windowHeight; y += dashHeight + dashGap) {
        framework::Rect dash(windowWidth / 2 - 3, y, 6, dashHeight);
        renderer->drawRect(dash, framework::Color(100, 100, 100));
    }

    // Draw title "PONG" using geometric pattern
    int titleY = windowHeight / 4;

    // P - using rectangles to form letter shape
    renderer->drawRect(framework::Rect(windowWidth / 2 - 120, titleY, 15, 60), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 105, titleY, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 105, titleY + 20, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 80, titleY, 15, 35), framework::Color::White());

    // O - using rectangles to form letter shape
    renderer->drawRect(framework::Rect(windowWidth / 2 - 50, titleY, 15, 60), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 35, titleY, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 35, titleY + 45, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 10, titleY, 15, 60), framework::Color::White());

    // N - using rectangles to form letter shape
    renderer->drawRect(framework::Rect(windowWidth / 2 + 20, titleY, 15, 60), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 35, titleY + 20, 20, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 50, titleY, 15, 60), framework::Color::White());

    // G - using rectangles to form letter shape
    renderer->drawRect(framework::Rect(windowWidth / 2 + 80, titleY, 15, 60), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 95, titleY, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 95, titleY + 45, 30, 15), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 95, titleY + 25, 15, 20), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 + 110, titleY + 30, 15, 15), framework::Color::White());

    // Draw simplified visual instructions using game elements
    int instructY = windowHeight / 2 + 50;

    // Show player paddle (left)
    renderer->drawRect(framework::Rect(windowWidth / 2 - 100, instructY, 15, 60), framework::Color::White());

    // Show movement arrows (simplified as lines)
    renderer->drawRect(framework::Rect(windowWidth / 2 - 70, instructY + 10, 20, 5), framework::Color(150, 150, 150));
    renderer->drawRect(framework::Rect(windowWidth / 2 - 60, instructY + 5, 5, 15), framework::Color(150, 150, 150));

    renderer->drawRect(framework::Rect(windowWidth / 2 - 70, instructY + 35, 20, 5), framework::Color(150, 150, 150));
    renderer->drawRect(framework::Rect(windowWidth / 2 - 60, instructY + 30, 5, 15), framework::Color(150, 150, 150));

    // Show AI paddle (right)
    renderer->drawRect(framework::Rect(windowWidth / 2 + 80, instructY, 15, 60), framework::Color::White());

    // Show ball in center
    framework::Rect ballRect(windowWidth / 2 - 8, instructY + 26, 16, 16);
    renderer->drawRect(ballRect, framework::Color::White());

    // Show "Press SPACE to Start" text with flashing effect
    static float flashTimer = 0.0f;
    flashTimer += 0.016f; // Approximate 60 FPS
    if (fmod(flashTimer, 1.0f) < 0.6f) {
        drawCenterText("PRESS SPACE TO START", windowHeight - 80, framework::Color(100, 200, 100));
    }

    // Show score indicators (5 points to win)
    int scoreY = windowHeight / 2 - 50;
    for (int i = 0; i < 5; i++) {
        // Player side
        renderer->drawRect(framework::Rect(100 + i * 25, scoreY, 15, 15), framework::Color(80, 80, 80));
        // AI side
        renderer->drawRect(framework::Rect(windowWidth - 200 + i * 25, scoreY, 15, 15), framework::Color(80, 80, 80));
    }
}

void PongGame::renderPlaying() {
    framework::IRenderer* renderer = getRenderer();

    // Draw game field
    drawGameField();

    // Draw paddles
    renderer->drawRect(playerPaddle_.rect, framework::Color::White());
    renderer->drawRect(aiPaddle_.rect, framework::Color::White());

    // Draw ball
    if (ball_.active) {
        framework::Rect ballRect(
            static_cast<int>(ball_.position.x - ball_.radius),
            static_cast<int>(ball_.position.y - ball_.radius),
            static_cast<int>(ball_.radius * 2),
            static_cast<int>(ball_.radius * 2)
        );
        renderer->drawRect(ballRect, framework::Color::White());
    }

    // Draw UI
    renderUI();

    // Show serve instruction if ball is not active
    if (!ball_.active) {
        // Flashing serve instruction
        static float serveFlashTimer = 0.0f;
        serveFlashTimer += 0.016f;
        if (fmod(serveFlashTimer, 1.0f) < 0.6f) {
            drawCenterText("PRESS SPACE TO SERVE", getConfig().windowHeight / 2 + 100, framework::Color(100, 200, 100));
        }
    }
}

void PongGame::renderGameOver() {
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Draw game field faded
    drawGameField();

    // Draw semi-transparent overlay
    framework::Rect overlay(0, 0, windowWidth, windowHeight);
    renderer->drawRect(overlay, framework::Color(0, 0, 0, 180));

    // Show final scores prominently
    int centerY = windowHeight / 2;

    // Player score display
    for (int i = 0; i < playerScore_; i++) {
        framework::Color color = (playerScore_ >= WINNING_SCORE) ? framework::Color::Green() : framework::Color::White();
        renderer->drawRect(framework::Rect(windowWidth / 2 - 150 + i * 30, centerY - 50, 20, 20), color);
    }

    // VS indicator
    renderer->drawRect(framework::Rect(windowWidth / 2 - 10, centerY - 50, 20, 5), framework::Color::White());
    renderer->drawRect(framework::Rect(windowWidth / 2 - 10, centerY - 35, 20, 5), framework::Color::White());

    // AI score display
    for (int i = 0; i < aiScore_; i++) {
        framework::Color color = (aiScore_ >= WINNING_SCORE) ? framework::Color::Red() : framework::Color::White();
        renderer->drawRect(framework::Rect(windowWidth / 2 + 50 + i * 30, centerY - 50, 20, 20), color);
    }

    // Result text
    if (playerScore_ >= WINNING_SCORE) {
        drawCenterText("YOU WIN", centerY + 20, framework::Color::Green());
    } else {
        drawCenterText("GAME OVER", centerY + 20, framework::Color::Red());
    }

    // Flashing restart instruction
    static float gameOverFlashTimer = 0.0f;
    gameOverFlashTimer += 0.016f;
    if (fmod(gameOverFlashTimer, 1.5f) < 0.75f) {
        drawCenterText("PRESS R TO RESTART", centerY + 60, framework::Color(200, 200, 200));
    }
}

void PongGame::renderPaused() {
    // Render the game scene faded
    renderPlaying();

    // Draw pause overlay
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;
    framework::Rect overlay(0, 0, windowWidth, windowHeight);
    renderer->drawRect(overlay, framework::Color(0, 0, 0, 150));

    // Draw pause text
    drawCenterText("PAUSED", windowHeight / 2 - 20, framework::Color::White());

    // Flashing resume instruction
    static float pauseFlashTimer = 0.0f;
    pauseFlashTimer += 0.016f;
    if (fmod(pauseFlashTimer, 1.0f) < 0.6f) {
        drawCenterText("PRESS P TO RESUME", windowHeight / 2 + 20, framework::Color(200, 200, 100));
    }
}

void PongGame::renderUI() {
    drawScore();
}

void PongGame::processInput() {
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
        }

        // Handle common inputs
        if (event.type == framework::InputEventType::KEY_DOWN) {
            if (event.keyCode == SDL_SCANCODE_ESCAPE) {
                std::cout << "ESC pressed - quitting game" << std::endl;
                quit();
            }
        }

        if (event.type == framework::InputEventType::QUIT) {
            std::cout << "Quit event received" << std::endl;
            quit();
        }
    }
}

void PongGame::handleMenuInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        if (event.keyCode == SDL_SCANCODE_SPACE) {
            startNewGame();
        }
    }
}

void PongGame::handlePlayingInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        switch (event.keyCode) {
            case SDL_SCANCODE_W:
                upPressed_ = true;
                break;
            case SDL_SCANCODE_S:
                downPressed_ = true;
                break;
            case SDL_SCANCODE_SPACE:
                if (!ball_.active) {
                    serveBall();
                }
                break;
            case SDL_SCANCODE_P:
                if (currentState_ == GameState::PLAYING) {
                    pauseGame();
                } else if (currentState_ == GameState::PAUSED) {
                    resumeGame();
                }
                break;
            case SDL_SCANCODE_F11:
                // F11 key: Toggle fullscreen
                std::cout << "F11 pressed - toggling fullscreen" << std::endl;
                toggleFullscreen();
                break;
            case SDL_SCANCODE_R:
                resetGame();
                break;
        }
    } else if (event.type == framework::InputEventType::KEY_UP) {
        switch (event.keyCode) {
            case SDL_SCANCODE_W:
                upPressed_ = false;
                break;
            case SDL_SCANCODE_S:
                downPressed_ = false;
                break;
        }
    }
}

void PongGame::handleGameOverInput(const framework::InputEvent& event) {
    if (event.type == framework::InputEventType::KEY_DOWN) {
        if (event.keyCode == SDL_SCANCODE_R) {
            resetGame();
        }
    }
}

void PongGame::resetBall() {
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    ball_.position = framework::Vector2(
        windowWidth / 2.0f,
        windowHeight / 2.0f
    );
    ball_.velocity = framework::Vector2(0.0f, 0.0f);
    ball_.active = false;
}

void PongGame::serveBall() {
    // Serve towards the player or AI randomly
    float direction = (rand() % 2 == 0) ? -1.0f : 1.0f;
    float angle = (rand() % 60 - 30) * M_PI / 180.0f; // -30 to +30 degrees

    ball_.velocity = framework::Vector2(
        direction * BALL_SPEED * cos(angle) * gameSpeed_,
        BALL_SPEED * sin(angle) * gameSpeed_
    );
    ball_.active = true;

    std::cout << "Ball served!" << std::endl;
}

void PongGame::updateBall(float deltaTime) {
    if (!ball_.active) {
        return;
    }

    int windowHeight = getConfig().windowHeight;

    // Update position
    ball_.position.x += ball_.velocity.x * deltaTime;
    ball_.position.y += ball_.velocity.y * deltaTime;

    // Bounce off top and bottom walls
    if (ball_.position.y <= ball_.radius) {
        ball_.position.y = ball_.radius;
        ball_.velocity.y = -ball_.velocity.y;
    } else if (ball_.position.y >= windowHeight - ball_.radius) {
        ball_.position.y = windowHeight - ball_.radius;
        ball_.velocity.y = -ball_.velocity.y;
    }
}

void PongGame::updatePlayerPaddle(float deltaTime) {
    int windowHeight = getConfig().windowHeight;

    // Move paddle based on input
    if (upPressed_ && !downPressed_) {
        playerPaddle_.rect.y -= static_cast<int>(playerPaddle_.speed * deltaTime);
    } else if (downPressed_ && !upPressed_) {
        playerPaddle_.rect.y += static_cast<int>(playerPaddle_.speed * deltaTime);
    }

    // Keep paddle within screen bounds
    if (playerPaddle_.rect.y < 0) {
        playerPaddle_.rect.y = 0;
    } else if (playerPaddle_.rect.y + playerPaddle_.rect.height > windowHeight) {
        playerPaddle_.rect.y = windowHeight - playerPaddle_.rect.height;
    }
}

void PongGame::updateAIPaddle(float deltaTime) {
    int windowHeight = getConfig().windowHeight;

    // Simple AI: follow the ball with some lag
    float paddleCenter = aiPaddle_.rect.y + aiPaddle_.rect.height / 2.0f;
    float targetY = ball_.position.y;

    // Add some prediction if ball is moving towards AI
    if (ball_.velocity.x > 0) {
        float timeToReach = (aiPaddle_.rect.x - ball_.position.x) / ball_.velocity.x;
        targetY = ball_.position.y + ball_.velocity.y * timeToReach;
    }

    // Move towards target with limited speed
    float diff = targetY - paddleCenter;
    float moveSpeed = aiPaddle_.speed * 0.8f * gameSpeed_; // Slightly slower than player

    if (std::abs(diff) > 5.0f) { // Dead zone to prevent jittering
        if (diff > 0) {
            aiPaddle_.rect.y += static_cast<int>(moveSpeed * deltaTime);
        } else {
            aiPaddle_.rect.y -= static_cast<int>(moveSpeed * deltaTime);
        }
    }

    // Keep paddle within screen bounds
    if (aiPaddle_.rect.y < 0) {
        aiPaddle_.rect.y = 0;
    } else if (aiPaddle_.rect.y + aiPaddle_.rect.height > windowHeight) {
        aiPaddle_.rect.y = windowHeight - aiPaddle_.rect.height;
    }
}

void PongGame::checkCollisions() {
    if (!ball_.active) {
        return;
    }

    // Check collision with player paddle
    if (ballPaddleCollision(ball_, playerPaddle_)) {
        ball_.velocity = calculateBallReflection(ball_, playerPaddle_);
        ball_.position.x = playerPaddle_.rect.x + playerPaddle_.rect.width + ball_.radius;
        std::cout << "Player paddle hit!" << std::endl;
    }

    // Check collision with AI paddle
    if (ballPaddleCollision(ball_, aiPaddle_)) {
        ball_.velocity = calculateBallReflection(ball_, aiPaddle_);
        ball_.position.x = aiPaddle_.rect.x - ball_.radius;
        std::cout << "AI paddle hit!" << std::endl;
    }
}

void PongGame::checkGoals() {
    if (!ball_.active) {
        return;
    }

    int windowWidth = getConfig().windowWidth;

    // Check if ball went past left paddle (AI scores)
    if (ball_.position.x <= 0) {
        aiScore_++;
        std::cout << "AI scores! Score: Player " << playerScore_ << " - " << aiScore_ << " AI" << std::endl;
        resetBall();
    }
    // Check if ball went past right paddle (Player scores)
    else if (ball_.position.x >= windowWidth) {
        playerScore_++;
        std::cout << "Player scores! Score: Player " << playerScore_ << " - " << aiScore_ << " AI" << std::endl;
        resetBall();
    }
}

bool PongGame::ballPaddleCollision(const Ball& ball, const Paddle& paddle) {
    // Simple AABB collision detection
    return (ball.position.x - ball.radius <= paddle.rect.x + paddle.rect.width &&
            ball.position.x + ball.radius >= paddle.rect.x &&
            ball.position.y - ball.radius <= paddle.rect.y + paddle.rect.height &&
            ball.position.y + ball.radius >= paddle.rect.y);
}

framework::Vector2 PongGame::calculateBallReflection(const Ball& ball, const Paddle& paddle) {
    // Calculate reflection with angle based on where ball hits paddle
    float paddleCenter = paddle.rect.y + paddle.rect.height / 2.0f;
    float hitOffset = (ball.position.y - paddleCenter) / (paddle.rect.height / 2.0f);

    // Clamp to reasonable angle range
    hitOffset = std::max(-0.8f, std::min(0.8f, hitOffset));

    // Calculate new velocity
    float speed = std::sqrt(ball.velocity.x * ball.velocity.x + ball.velocity.y * ball.velocity.y);
    speed *= 1.05f; // Slightly increase speed with each hit
    speed = std::min(speed, BALL_SPEED * 2.0f); // Cap maximum speed

    float newX = -ball.velocity.x / std::abs(ball.velocity.x) * speed * 0.8f;
    float newY = hitOffset * speed * 0.6f;

    return framework::Vector2(newX, newY);
}

void PongGame::resetGame() {
    std::cout << "Resetting game..." << std::endl;
    playerScore_ = 0;
    aiScore_ = 0;
    gameSpeed_ = 1.0f;
    currentState_ = GameState::MENU;
    gameStarted_ = false;
    initializeGame();
}

void PongGame::startNewGame() {
    std::cout << "Starting new game..." << std::endl;
    currentState_ = GameState::PLAYING;
    gameStarted_ = true;
    resetBall();
}

void PongGame::pauseGame() {
    if (currentState_ == GameState::PLAYING) {
        currentState_ = GameState::PAUSED;
        std::cout << "Game paused" << std::endl;
    }
}

void PongGame::resumeGame() {
    if (currentState_ == GameState::PAUSED) {
        currentState_ = GameState::PLAYING;
        std::cout << "Game resumed" << std::endl;
    }
}

void PongGame::drawLetter(char letter, int x, int y, const framework::Color& color) {
    framework::IRenderer* renderer = getRenderer();
    const int letterWidth = 12;
    const int letterHeight = 16;
    const int pixelSize = 2;

    // Simple bitmap font - each letter is defined as a pattern
    switch (letter) {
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
        case 'E':
            // E shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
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
        case 'A':
            // A shape
            for (int i = 2; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 2; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 6, pixelSize, pixelSize), color);
            break;
        case 'C':
            // C shape
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 8, y + 12, pixelSize, pixelSize), color);
            break;
        case 'T':
            // T shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 8; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            break;
        case 'O':
            // O shape
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'N':
            // N shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 6, pixelSize, pixelSize), color);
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
        case 'V':
            // V shape
            for (int i = 0; i < 6; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 6; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 12, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 14, pixelSize, pixelSize), color);
            break;
        case 'I':
            // I shape
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 4, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 5; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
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
        case 'U':
            // U shape
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 7; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 1; i < 4; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            break;
        case 'M':
            // M shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x + 8, y + i * pixelSize, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 2, y + 2, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 4, y + 4, pixelSize, pixelSize), color);
            renderer->drawRect(framework::Rect(x + 6, y + 2, pixelSize, pixelSize), color);
            break;
        case 'D':
            // D shape
            for (int i = 0; i < 8; i++) renderer->drawRect(framework::Rect(x, y + i * pixelSize, pixelSize, pixelSize), color);
            for (int i = 0; i < 3; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y, pixelSize, pixelSize), color);
            for (int i = 0; i < 3; i++) renderer->drawRect(framework::Rect(x + i * pixelSize, y + 14, pixelSize, pixelSize), color);
            for (int i = 1; i < 7; i++) renderer->drawRect(framework::Rect(x + 6, y + i * pixelSize, pixelSize, pixelSize), color);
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

void PongGame::drawText(const std::string& text, int x, int y, const framework::Color& color) {
    const int letterSpacing = 14;
    for (size_t i = 0; i < text.length(); i++) {
        drawLetter(std::toupper(text[i]), x + i * letterSpacing, y, color);
    }
}

void PongGame::drawCenterText(const std::string& text, int y, const framework::Color& color) {
    int windowWidth = getConfig().windowWidth;
    int textWidth = text.length() * 14; // 14 pixels per character with spacing
    int startX = (windowWidth - textWidth) / 2;
    drawText(text, startX, y, color);
}

void PongGame::drawScore() {
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;

    // Draw score rectangles as placeholders
    // Player score (left side)
    for (int i = 0; i < playerScore_; i++) {
        framework::Rect scoreRect(50 + i * 25, 50, 20, 20);
        renderer->drawRect(scoreRect, framework::Color::White());
    }

    // AI score (right side)
    for (int i = 0; i < aiScore_; i++) {
        framework::Rect scoreRect(windowWidth - 100 - i * 25, 50, 20, 20);
        renderer->drawRect(scoreRect, framework::Color::White());
    }
}

void PongGame::drawGameField() {
    framework::IRenderer* renderer = getRenderer();
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Draw center line (dashed effect with multiple rectangles)
    int dashHeight = 20;
    int dashGap = 15;
    for (int y = 0; y < windowHeight; y += dashHeight + dashGap) {
        framework::Rect dash(windowWidth / 2 - 2, y, 4, dashHeight);
        renderer->drawRect(dash, framework::Color(100, 100, 100));
    }

    // Draw top and bottom borders
    renderer->drawRect(framework::Rect(0, 0, windowWidth, 5), framework::Color::White());
    renderer->drawRect(framework::Rect(0, windowHeight - 5, windowWidth, 5), framework::Color::White());
}