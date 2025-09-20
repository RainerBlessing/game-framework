#ifndef FRAMEWORK_CORE_GAME_H
#define FRAMEWORK_CORE_GAME_H

#include "IGame.h"
#include "GameLoop.h"
#include "../rendering/IRenderer.h"
#include "../scene/SceneManager.h"
#include "../scene/GameStateManager.h"
#include "../input/InputManager.h"
#include "../ui/ApplicationFrame.h"
#include <memory>
#include <string>
#include <map>

namespace framework {

/**
 * @brief Game configuration structure
 */
struct GameConfig {
    std::string title;              // Game window title
    int windowWidth;                // Initial window width
    int windowHeight;               // Initial window height
    int targetFPS;                  // Target frames per second
    bool fullscreen;                // Start in fullscreen mode
    bool vsyncEnabled;              // Enable VSync
    bool resizable;                 // Allow window resizing
    std::string configFile;         // Configuration file path
    std::string assetsPath;         // Assets directory path

    GameConfig()
        : title("Framework Game"), windowWidth(800), windowHeight(600),
          targetFPS(60), fullscreen(false), vsyncEnabled(true),
          resizable(true), configFile("game.conf"), assetsPath("assets") {}
};

/**
 * @brief Game lifecycle callback types
 */
using GameInitCallback = std::function<bool()>;
using GameUpdateCallback = std::function<void(float)>;
using GameRenderCallback = std::function<void()>;
using GameShutdownCallback = std::function<void()>;

/**
 * @brief Concrete base implementation of IGame interface
 *
 * Provides a complete game framework foundation with integrated:
 * - Rendering system (IRenderer)
 * - Scene management (SceneManager, GameStateManager)
 * - Input handling (InputManager)
 * - UI framework (ApplicationFrame)
 * - Game loop with configurable timing
 * - Configuration management
 * - Event handling
 *
 * Designed to be extended by concrete game implementations.
 */
class Game : public IGame {
public:
    /**
     * @brief Constructor
     * @param config Game configuration
     */
    explicit Game(const GameConfig& config = GameConfig());

    /**
     * @brief Destructor
     */
    virtual ~Game();

    // IGame interface implementation
    bool init() override;
    void update(float deltaTime) override;
    void render() override;
    bool handleEvent(void* event) override;
    void cleanup() override;

    /**
     * @brief Run the game with integrated game loop
     * @return Exit code (0 for success)
     */
    virtual int run();

    /**
     * @brief Request game shutdown
     */
    virtual void quit();

    /**
     * @brief Check if game is running
     * @return true if running
     */
    bool isRunning() const;

    // Framework component access
    /**
     * @brief Get renderer instance
     * @return Pointer to renderer
     */
    IRenderer* getRenderer() const { return renderer_.get(); }

    /**
     * @brief Get scene manager instance
     * @return Pointer to scene manager
     */
    SceneManager* getSceneManager() const { return sceneManager_.get(); }

    /**
     * @brief Get game state manager instance
     * @return Pointer to game state manager
     */
    GameStateManager* getGameStateManager() const { return gameStateManager_.get(); }

    /**
     * @brief Get input manager instance
     * @return Pointer to input manager
     */
    InputManager* getInputManager() const { return inputManager_.get(); }

    /**
     * @brief Get application frame instance
     * @return Pointer to application frame
     */
    ApplicationFrame* getApplicationFrame() const { return applicationFrame_.get(); }

    /**
     * @brief Get game loop instance
     * @return Pointer to game loop
     */
    GameLoop* getGameLoop() const { return gameLoop_.get(); }

    // Configuration management
    /**
     * @brief Get game configuration
     * @return Reference to current configuration
     */
    const GameConfig& getConfig() const { return config_; }

    /**
     * @brief Update game configuration
     * @param config New configuration
     */
    void setConfig(const GameConfig& config);

    /**
     * @brief Save configuration to file
     * @return true if successful
     */
    virtual bool saveConfig() const;

    /**
     * @brief Load configuration from file
     * @return true if successful
     */
    virtual bool loadConfig();

    // Event callbacks for customization
    /**
     * @brief Set custom initialization callback
     * @param callback Function to call during initialization
     */
    void setInitCallback(GameInitCallback callback) { initCallback_ = callback; }

    /**
     * @brief Set custom update callback
     * @param callback Function to call during updates
     */
    void setUpdateCallback(GameUpdateCallback callback) { updateCallback_ = callback; }

    /**
     * @brief Set custom render callback
     * @param callback Function to call during rendering
     */
    void setRenderCallback(GameRenderCallback callback) { renderCallback_ = callback; }

    /**
     * @brief Set custom shutdown callback
     * @param callback Function to call during shutdown
     */
    void setShutdownCallback(GameShutdownCallback callback) { shutdownCallback_ = callback; }

    // Utility methods
    /**
     * @brief Set window title
     * @param title New window title
     */
    void setWindowTitle(const std::string& title);

    /**
     * @brief Toggle fullscreen mode
     */
    void toggleFullscreen();

    /**
     * @brief Set fullscreen mode
     * @param fullscreen true for fullscreen
     */
    void setFullscreen(bool fullscreen);

    /**
     * @brief Check if window is fullscreen
     * @return true if fullscreen
     */
    bool isFullscreen() const;

    /**
     * @brief Pause the game
     */
    void pause();

    /**
     * @brief Resume the game
     */
    void resume();

    /**
     * @brief Check if game is paused
     * @return true if paused
     */
    bool isPaused() const;

protected:
    // Virtual methods for subclass customization
    /**
     * @brief Initialize game-specific systems
     * Called after framework initialization
     * @return true if successful
     */
    virtual bool onInitialize() { return true; }

    /**
     * @brief Update game-specific logic
     * Called during each update cycle
     * @param deltaTime Time since last update
     */
    virtual void onUpdate(float deltaTime) {}

    /**
     * @brief Render game-specific content
     * Called during each render cycle
     */
    virtual void onRender() {}

    /**
     * @brief Handle game-specific events
     * @param event Platform-specific event
     * @return true if event was handled
     */
    virtual bool onHandleEvent(void* event) { return false; }

    /**
     * @brief Cleanup game-specific resources
     * Called before framework cleanup
     */
    virtual void onCleanup() {}

    /**
     * @brief Create and configure renderer
     * @return Renderer instance or nullptr on failure
     */
    virtual std::unique_ptr<IRenderer> createRenderer();

    /**
     * @brief Initialize framework components
     * @return true if successful
     */
    virtual bool initializeFramework();

    /**
     * @brief Shutdown framework components
     */
    virtual void shutdownFramework();

    // Configuration helpers
    /**
     * @brief Load configuration value
     * @param key Configuration key
     * @param defaultValue Default value if key not found
     * @return Configuration value
     */
    std::string getConfigValue(const std::string& key, const std::string& defaultValue = "") const;

    /**
     * @brief Save configuration value
     * @param key Configuration key
     * @param value Value to save
     */
    void setConfigValue(const std::string& key, const std::string& value);

private:
    GameConfig config_;
    bool initialized_;
    bool running_;

    // Framework components
    std::unique_ptr<IRenderer> renderer_;
    std::unique_ptr<SceneManager> sceneManager_;
    std::unique_ptr<GameStateManager> gameStateManager_;
    std::unique_ptr<InputManager> inputManager_;
    std::unique_ptr<ApplicationFrame> applicationFrame_;
    std::unique_ptr<GameLoop> gameLoop_;

    // Configuration storage
    std::map<std::string, std::string> configData_;

    // Event callbacks
    GameInitCallback initCallback_;
    GameUpdateCallback updateCallback_;
    GameRenderCallback renderCallback_;
    GameShutdownCallback shutdownCallback_;

    /**
     * @brief Initialize input system
     * @return true if successful
     */
    bool initializeInput();

    /**
     * @brief Initialize rendering system
     * @return true if successful
     */
    bool initializeRendering();

    /**
     * @brief Initialize scene management
     * @return true if successful
     */
    bool initializeSceneManagement();

    /**
     * @brief Initialize UI system
     * @return true if successful
     */
    bool initializeUI();

    /**
     * @brief Process system events
     */
    void processEvents();

    /**
     * @brief Update performance statistics
     */
    void updatePerformanceStats();
};

} // namespace framework

#endif // FRAMEWORK_CORE_GAME_H