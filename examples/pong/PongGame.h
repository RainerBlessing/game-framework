#ifndef EXAMPLES_PONG_PONGGAME_H
#define EXAMPLES_PONG_PONGGAME_H

#include "../../framework/core/Game.h"
#include "../../framework/rendering/IRenderer.h"
#include "../../framework/core/Vector2.h"

/**
 * @brief Pong Game Example
 *
 * This example demonstrates intermediate usage of the game framework:
 * - Game state management and multiple scenes
 * - Real-time collision detection
 * - AI paddle behavior
 * - Score tracking and UI
 * - Input handling for gameplay
 *
 * Controls:
 * - W/S: Player paddle up/down
 * - ESC: Quit game
 * - SPACE: Serve ball (when stopped)
 * - R: Reset game
 */
class PongGame : public framework::Game {
public:
    /**
     * @brief Constructor
     */
    PongGame();

    /**
     * @brief Destructor
     */
    virtual ~PongGame();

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
        PAUSED
    };

    GameState currentState_;
    bool gameStarted_;
    int playerScore_;
    int aiScore_;
    float gameSpeed_;

    // Game objects
    struct Paddle {
        framework::Rect rect;
        float speed;
        float targetY; // For AI

        Paddle() : speed(300.0f), targetY(0.0f) {}
    };

    struct Ball {
        framework::Vector2 position;
        framework::Vector2 velocity;
        float radius;
        bool active;

        Ball() : radius(8.0f), active(false) {}
    };

    Paddle playerPaddle_;
    Paddle aiPaddle_;
    Ball ball_;

    // Game constants
    static const int PADDLE_WIDTH = 15;
    static const int PADDLE_HEIGHT = 80;
    static const int WINNING_SCORE = 5;

    // Game logic methods
    void initializeGame();
    void updateMenu(float deltaTime);
    void updatePlaying(float deltaTime);
    void updateGameOver(float deltaTime);
    void updatePaused(float deltaTime);

    void renderMenu();
    void renderPlaying();
    void renderGameOver();
    void renderPaused();
    void renderUI();

    // Input processing
    void processInput();
    void handleMenuInput(const framework::InputEvent& event);
    void handlePlayingInput(const framework::InputEvent& event);
    void handleGameOverInput(const framework::InputEvent& event);

    // Game mechanics
    void resetBall();
    void serveBall();
    void updateBall(float deltaTime);
    void updatePlayerPaddle(float deltaTime);
    void updateAIPaddle(float deltaTime);
    void checkCollisions();
    void checkGoals();

    // Collision detection
    bool ballPaddleCollision(const Ball& ball, const Paddle& paddle);
    framework::Vector2 calculateBallReflection(const Ball& ball, const Paddle& paddle);

    // Utility methods
    void resetGame();
    void startNewGame();
    void pauseGame();
    void resumeGame();

    // UI helpers
    void drawLetter(char letter, int x, int y, const framework::Color& color);
    void drawText(const std::string& text, int x, int y, const framework::Color& color);
    void drawCenterText(const std::string& text, int y, const framework::Color& color);
    void drawScore();
    void drawGameField();

    // Input state
    bool upPressed_;
    bool downPressed_;
    bool spacePressed_;
    bool pausePressed_;
};

#endif // EXAMPLES_PONG_PONGGAME_H