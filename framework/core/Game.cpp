#include "Game.h"
#include "../rendering/SDL2Renderer.h"
#include <fstream>
#include <sstream>

namespace framework {

Game::Game(const GameConfig& config)
    : config_(config), initialized_(false), running_(false) {
}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    if (initialized_) {
        return true;
    }

    // Initialize framework components in order
    if (!initializeFramework()) {
        return false;
    }

    // Call custom initialization
    if (!onInitialize()) {
        return false;
    }

    // Call external initialization callback if set
    if (initCallback_ && !initCallback_()) {
        return false;
    }

    initialized_ = true;
    return true;
}

void Game::update(float deltaTime) {
    if (!initialized_) {
        return;
    }

    // Process system events first
    processEvents();

    // Poll input events
    if (inputManager_) {
        inputManager_->pollEvents();
    }

    // Update scene management
    if (gameStateManager_) {
        gameStateManager_->update(deltaTime);
    } else if (sceneManager_) {
        sceneManager_->update(deltaTime);
    }

    // Call custom update logic
    onUpdate(deltaTime);

    // Call external update callback if set
    if (updateCallback_) {
        updateCallback_(deltaTime);
    }

    // Update performance statistics
    updatePerformanceStats();
}

void Game::render() {
    if (!initialized_ || !renderer_) {
        return;
    }

    // Clear screen
    renderer_->clear();

    // Render scenes
    if (gameStateManager_) {
        // Game state manager handles scene rendering
    } else if (sceneManager_) {
        sceneManager_->render();
    }

    // Call custom render logic
    onRender();

    // Call external render callback if set
    if (renderCallback_) {
        renderCallback_();
    }

    // Present rendered frame
    renderer_->present();
}

bool Game::handleEvent(void* event) {
    if (!initialized_) {
        return false;
    }

    bool handled = false;

    // Input manager handles events via pollEvents(), not directly
    // Event handling is done through the event queue

    // Pass to scene management if not handled
    if (!handled) {
        if (gameStateManager_) {
            handled = gameStateManager_->handleEvent(event);
        } else if (sceneManager_) {
            handled = sceneManager_->handleEvent(event);
        }
    }

    // Pass to custom event handling if not handled
    if (!handled) {
        handled = onHandleEvent(event);
    }

    return handled;
}

void Game::cleanup() {
    if (!initialized_) {
        return;
    }

    // Call custom cleanup
    onCleanup();

    // Call external cleanup callback if set
    if (shutdownCallback_) {
        shutdownCallback_();
    }

    // Save configuration
    saveConfig();

    // Shutdown framework components
    shutdownFramework();

    initialized_ = false;
}

int Game::run() {
    if (!init()) {
        return -1;
    }

    running_ = true;

    // Create and configure game loop
    if (!gameLoop_) {
        gameLoop_ = std::unique_ptr<GameLoop>(new GameLoop());
    }

    GameLoopConfig loopConfig;
    loopConfig.targetFPS = config_.targetFPS;
    loopConfig.vsyncEnabled = config_.vsyncEnabled;

    if (!gameLoop_->initialize(loopConfig)) {
        cleanup();
        return -2;
    }

    gameLoop_->setGame(this);

    // Run the main loop
    int result = gameLoop_->run();

    cleanup();
    return result;
}

void Game::quit() {
    running_ = false;
    if (gameLoop_) {
        gameLoop_->quit();
    }
}

bool Game::isRunning() const {
    return running_ && gameLoop_ && gameLoop_->isRunning();
}

void Game::setConfig(const GameConfig& config) {
    config_ = config;
}

bool Game::saveConfig() const {
    std::ofstream file(config_.configFile);
    if (!file.is_open()) {
        return false;
    }

    // Save basic configuration
    file << "title=" << config_.title << "\n";
    file << "windowWidth=" << config_.windowWidth << "\n";
    file << "windowHeight=" << config_.windowHeight << "\n";
    file << "targetFPS=" << config_.targetFPS << "\n";
    file << "fullscreen=" << (config_.fullscreen ? "1" : "0") << "\n";
    file << "vsync=" << (config_.vsyncEnabled ? "1" : "0") << "\n";
    file << "resizable=" << (config_.resizable ? "1" : "0") << "\n";

    // Save custom configuration values
    for (const auto& pair : configData_) {
        file << pair.first << "=" << pair.second << "\n";
    }

    return file.good();
}

bool Game::loadConfig() {
    std::ifstream file(config_.configFile);
    if (!file.is_open()) {
        return false; // Config file doesn't exist, use defaults
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue; // Skip empty lines and comments
        }

        size_t pos = line.find('=');
        if (pos == std::string::npos) {
            continue; // Invalid line format
        }

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // Parse basic configuration
        if (key == "title") {
            config_.title = value;
        } else if (key == "windowWidth") {
            config_.windowWidth = std::stoi(value);
        } else if (key == "windowHeight") {
            config_.windowHeight = std::stoi(value);
        } else if (key == "targetFPS") {
            config_.targetFPS = std::stoi(value);
        } else if (key == "fullscreen") {
            config_.fullscreen = (value == "1");
        } else if (key == "vsync") {
            config_.vsyncEnabled = (value == "1");
        } else if (key == "resizable") {
            config_.resizable = (value == "1");
        } else {
            // Store custom configuration
            configData_[key] = value;
        }
    }

    return true;
}

void Game::setWindowTitle(const std::string& title) {
    config_.title = title;
    // TODO: Update window title if renderer supports it
}

void Game::toggleFullscreen() {
    setFullscreen(!isFullscreen());
}

void Game::setFullscreen(bool fullscreen) {
    config_.fullscreen = fullscreen;

    // Update renderer fullscreen state if renderer is available
    if (renderer_) {
        renderer_->setFullscreen(fullscreen);

        // Ensure logical size is maintained for proper scaling
        renderer_->setLogicalSize(config_.windowWidth, config_.windowHeight);
    }
}

bool Game::isFullscreen() const {
    return config_.fullscreen;
}

void Game::pause() {
    if (gameLoop_) {
        gameLoop_->pause();
    }
}

void Game::resume() {
    if (gameLoop_) {
        gameLoop_->resume();
    }
}

bool Game::isPaused() const {
    return gameLoop_ && gameLoop_->isPaused();
}

std::unique_ptr<IRenderer> Game::createRenderer() {
    // Create SDL2 renderer with configuration
    auto renderer = std::unique_ptr<IRenderer>(new SDL2Renderer(
        config_.title.c_str(), config_.windowWidth, config_.windowHeight,
        config_.fullscreen ? SDL_WINDOW_FULLSCREEN : 0));

    // Additional renderer setup
    renderer->setVSync(config_.vsyncEnabled);

    // Set logical size for proper scaling
    renderer->setLogicalSize(config_.windowWidth, config_.windowHeight);

    return renderer;
}

bool Game::initializeFramework() {
    // Load configuration first
    loadConfig();

    // Initialize components in dependency order
    if (!initializeRendering()) {
        return false;
    }

    if (!initializeInput()) {
        return false;
    }

    if (!initializeSceneManagement()) {
        return false;
    }

    if (!initializeUI()) {
        return false;
    }

    return true;
}

void Game::shutdownFramework() {
    // Shutdown in reverse order
    applicationFrame_.reset();
    gameStateManager_.reset();
    sceneManager_.reset();
    inputManager_.reset();
    renderer_.reset();
    gameLoop_.reset();
}

std::string Game::getConfigValue(const std::string& key, const std::string& defaultValue) const {
    auto it = configData_.find(key);
    return (it != configData_.end()) ? it->second : defaultValue;
}

void Game::setConfigValue(const std::string& key, const std::string& value) {
    configData_[key] = value;
}

bool Game::initializeInput() {
    inputManager_ = std::unique_ptr<InputManager>(new InputManager());
    return inputManager_->initialize();
}

bool Game::initializeRendering() {
    renderer_ = createRenderer();
    return renderer_ != nullptr;
}

bool Game::initializeSceneManagement() {
    // Create scene manager
    sceneManager_ = std::unique_ptr<SceneManager>(new SceneManager());
    if (!sceneManager_->initialize(renderer_.get())) {
        return false;
    }

    // Create game state manager
    gameStateManager_ = std::unique_ptr<GameStateManager>(new GameStateManager());
    if (!gameStateManager_->initialize(sceneManager_.get())) {
        return false;
    }

    return true;
}

bool Game::initializeUI() {
    // UI initialization is optional - can be implemented by subclasses
    // For now, we don't create ApplicationFrame automatically
    return true;
}

void Game::processEvents() {
    // Event processing is typically handled by the platform-specific code
    // This method can be overridden by subclasses for custom event handling
}

void Game::updatePerformanceStats() {
    // Performance statistics are handled by the GameLoop
    // This method can be extended by subclasses for custom metrics
}

} // namespace framework