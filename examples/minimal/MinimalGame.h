#ifndef EXAMPLES_MINIMAL_MINIMALGAME_H
#define EXAMPLES_MINIMAL_MINIMALGAME_H

#include "../../framework/core/Game.h"
#include "../../framework/rendering/IRenderer.h"

/**
 * @brief Minimal Game Example
 *
 * This example demonstrates the simplest possible usage of the game framework.
 * It shows how to:
 * - Create a game class by inheriting from framework::Game
 * - Set up basic configuration
 * - Handle initialization, updates, rendering, and cleanup
 * - Draw simple shapes and colors
 *
 * This serves as a starting point for understanding the framework structure.
 */
class MinimalGame : public framework::Game {
public:
    /**
     * @brief Constructor
     *
     * Creates a minimal game with basic configuration.
     */
    MinimalGame();

    /**
     * @brief Destructor
     */
    virtual ~MinimalGame();

protected:
    // Override framework::Game virtual methods for custom behavior

    /**
     * @brief Initialize game-specific resources
     *
     * Called once after the framework is initialized.
     * Use this to load assets, set up game state, etc.
     *
     * @return true if initialization succeeded, false to exit
     */
    bool onInitialize() override;

    /**
     * @brief Update game logic
     *
     * Called every frame to update game state.
     * This is where you put your game logic.
     *
     * @param deltaTime Time elapsed since last update (in seconds)
     */
    void onUpdate(float deltaTime) override;

    /**
     * @brief Render game content
     *
     * Called every frame to draw the game.
     * The framework handles screen clearing and presentation.
     */
    void onRender() override;

    /**
     * @brief Handle input events
     *
     * Called when input events occur (keyboard, mouse, etc.).
     *
     * @param event Platform-specific event data
     * @return true if event was handled, false to pass to framework
     */
    bool onHandleEvent(void* event) override;

    /**
     * @brief Clean up game resources
     *
     * Called once before shutdown to clean up resources.
     */
    void onCleanup() override;

    /**
     * @brief Handle window resize
     *
     * Called when the game window is resized.
     *
     * @param width New window width
     * @param height New window height
     */
    void onResize(int width, int height) override;

    /**
     * @brief Handle focus changes
     *
     * Called when the game window gains or loses focus.
     *
     * @param hasFocus true if window gained focus, false if lost
     */
    void onFocusChanged(bool hasFocus) override;

private:
    /**
     * @brief Create game configuration
     *
     * Sets up window size, title, and other game settings.
     *
     * @return Configured GameConfig structure
     */
    framework::GameConfig createGameConfig();

    // Simple game state
    float colorTransition_;     ///< Used to animate background color
    bool showInstructions_;     ///< Whether to show help text
    float instructionTimer_;    ///< Timer for instruction display

    /**
     * @brief Process input events from the framework
     */
    void processInput();
};

#endif // EXAMPLES_MINIMAL_MINIMALGAME_H