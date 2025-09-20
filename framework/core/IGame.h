#ifndef FRAMEWORK_CORE_IGAME_H
#define FRAMEWORK_CORE_IGAME_H

namespace framework {

/**
 * @brief Abstract base interface for game implementations
 *
 * This interface defines the core lifecycle methods that every game
 * must implement. The framework will call these methods at appropriate
 * times during the game execution.
 */
class IGame {
public:
    /**
     * @brief Virtual destructor for proper cleanup
     */
    virtual ~IGame() = default;

    /**
     * @brief Initialize the game
     *
     * Called once at the start of the game. Use this to load resources,
     * initialize game state, and set up initial scenes.
     *
     * @return true if initialization successful, false otherwise
     */
    virtual bool init() = 0;

    /**
     * @brief Update game logic
     *
     * Called once per frame with the elapsed time since last update.
     * This is where game logic, physics, AI, and state updates happen.
     *
     * @param deltaTime Time elapsed since last update in seconds
     */
    virtual void update(float deltaTime) = 0;

    /**
     * @brief Render the game
     *
     * Called once per frame after update. This is where all rendering
     * operations should occur. The framework handles screen clearing
     * and presenting.
     */
    virtual void render() = 0;

    /**
     * @brief Handle input events
     *
     * Called when input events are available. Override to process
     * keyboard, mouse, and controller input.
     *
     * @param event The input event to handle
     * @return true if event was handled, false to pass to next handler
     */
    virtual bool handleEvent(void* event) = 0;

    /**
     * @brief Clean up game resources
     *
     * Called once when the game is shutting down. Release all
     * resources, save game state if needed, and perform cleanup.
     */
    virtual void cleanup() = 0;

    /**
     * @brief Check if game should continue running
     *
     * Called each frame to determine if the game loop should continue.
     * Return false to initiate shutdown.
     *
     * @return true to continue running, false to shutdown
     */
    virtual bool isRunning() const = 0;

    /**
     * @brief Handle window resize events
     *
     * Called when the game window is resized. Override to adjust
     * viewport, UI scaling, or rendering settings.
     *
     * @param width New window width in pixels
     * @param height New window height in pixels
     */
    virtual void onResize(int width, int height) = 0;

    /**
     * @brief Handle window focus events
     *
     * Called when window gains or loses focus. Can be used to
     * pause/resume game, mute audio, etc.
     *
     * @param hasFocus true if window has focus, false otherwise
     */
    virtual void onFocusChanged(bool hasFocus) = 0;
};

} // namespace framework

#endif // FRAMEWORK_CORE_IGAME_H