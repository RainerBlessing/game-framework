#include "SceneManager.h"
#include <algorithm>

namespace framework {

SceneManager::SceneManager()
    : renderer_(nullptr), paused_(false), initialized_(false) {
}

SceneManager::~SceneManager() {
    shutdown();
}

bool SceneManager::initialize(IRenderer* renderer) {
    if (!renderer) {
        return false;
    }

    renderer_ = renderer;
    initialized_ = true;
    return true;
}

void SceneManager::shutdown() {
    if (!initialized_) {
        return;
    }

    // Clear all scenes
    clearScenes();

    // Clear factories
    sceneFactories_.clear();

    renderer_ = nullptr;
    initialized_ = false;
}

void SceneManager::registerScene(const std::string& sceneName, SceneFactory factory) {
    if (!factory) {
        return;
    }

    sceneFactories_[sceneName] = factory;
}

void SceneManager::unregisterScene(const std::string& sceneName) {
    sceneFactories_.erase(sceneName);
}

bool SceneManager::pushScene(const std::string& sceneName, const TransitionConfig& config) {
    if (!initialized_ || isTransitioning()) {
        return false;
    }

    auto scene = createScene(sceneName);
    if (!scene) {
        return false;
    }

    return pushScene(std::move(scene), config);
}

bool SceneManager::pushScene(std::unique_ptr<IScene> scene, const TransitionConfig& config) {
    if (!initialized_ || !scene || isTransitioning()) {
        return false;
    }

    // Deactivate current scene if any
    if (!sceneStack_.empty()) {
        deactivateScene(sceneStack_.back().get());
    }

    // Create scene entry
    auto entry = std::unique_ptr<SceneEntry>(new SceneEntry(std::move(scene), ""));
    if (!initializeScene(entry.get())) {
        return false;
    }

    // Start transition if requested
    if (config.type != TransitionType::None) {
        startTransition(config);
    }

    // Add to stack and activate
    sceneStack_.push_back(std::move(entry));
    activateScene(sceneStack_.back().get());

    return true;
}

bool SceneManager::popScene(const TransitionConfig& config) {
    if (!initialized_ || sceneStack_.empty() || isTransitioning()) {
        return false;
    }

    // Start transition if requested
    if (config.type != TransitionType::None) {
        startTransition(config);
    }

    // Deactivate and cleanup current scene
    auto& currentEntry = sceneStack_.back();
    deactivateScene(currentEntry.get());
    cleanupScene(currentEntry.get());

    // Remove from stack
    sceneStack_.pop_back();

    // Activate previous scene if any
    if (!sceneStack_.empty()) {
        activateScene(sceneStack_.back().get());
    }

    return true;
}

bool SceneManager::replaceScene(const std::string& sceneName, const TransitionConfig& config) {
    if (!initialized_ || isTransitioning()) {
        return false;
    }

    auto scene = createScene(sceneName);
    if (!scene) {
        return false;
    }

    return replaceScene(std::move(scene), config);
}

bool SceneManager::replaceScene(std::unique_ptr<IScene> scene, const TransitionConfig& config) {
    if (!initialized_ || !scene || isTransitioning()) {
        return false;
    }

    // Start transition if requested
    if (config.type != TransitionType::None) {
        startTransition(config);
    }

    // Cleanup current scene if any
    if (!sceneStack_.empty()) {
        auto& currentEntry = sceneStack_.back();
        deactivateScene(currentEntry.get());
        cleanupScene(currentEntry.get());
        sceneStack_.pop_back();
    }

    // Create and add new scene
    auto entry = std::unique_ptr<SceneEntry>(new SceneEntry(std::move(scene), ""));
    if (!initializeScene(entry.get())) {
        return false;
    }

    sceneStack_.push_back(std::move(entry));
    activateScene(sceneStack_.back().get());

    return true;
}

void SceneManager::clearScenes(const TransitionConfig& config) {
    if (!initialized_) {
        return;
    }

    // Start transition if requested
    if (config.type != TransitionType::None && !sceneStack_.empty()) {
        startTransition(config);
    }

    // Cleanup all scenes
    for (auto& entry : sceneStack_) {
        if (entry->active) {
            deactivateScene(entry.get());
        }
        cleanupScene(entry.get());
    }

    sceneStack_.clear();
}

IScene* SceneManager::getCurrentScene() const {
    if (sceneStack_.empty()) {
        return nullptr;
    }
    return sceneStack_.back()->scene.get();
}

IScene* SceneManager::getScene(size_t index) const {
    if (index >= sceneStack_.size()) {
        return nullptr;
    }
    return sceneStack_[sceneStack_.size() - 1 - index]->scene.get();
}

size_t SceneManager::getSceneCount() const {
    return sceneStack_.size();
}

bool SceneManager::isEmpty() const {
    return sceneStack_.empty();
}

void SceneManager::update(float deltaTime) {
    if (!initialized_ || paused_) {
        return;
    }

    // Update transition
    if (isTransitioning()) {
        updateTransition(deltaTime);
    }

    // Update active scenes (usually just the top one)
    for (auto& entry : sceneStack_) {
        if (entry->active && entry->scene) {
            entry->scene->onUpdate(deltaTime);
        }
    }
}

void SceneManager::render() {
    if (!initialized_ || !renderer_) {
        return;
    }

    // Render scenes (may render multiple for overlays)
    for (auto& entry : sceneStack_) {
        if (entry->active && entry->scene) {
            entry->scene->onRender(renderer_);
        }
    }

    // Render transition effect
    if (isTransitioning()) {
        renderTransition();
    }
}

bool SceneManager::handleEvent(void* event) {
    if (!initialized_ || paused_ || sceneStack_.empty()) {
        return false;
    }

    // Pass event to current (top) scene first
    auto& currentEntry = sceneStack_.back();
    if (currentEntry->active && currentEntry->scene) {
        return currentEntry->scene->handleEvent(event);
    }

    return false;
}

bool SceneManager::isSceneRegistered(const std::string& sceneName) const {
    return sceneFactories_.find(sceneName) != sceneFactories_.end();
}

bool SceneManager::isTransitioning() const {
    return transition_.active;
}

float SceneManager::getTransitionProgress() const {
    if (!isTransitioning()) {
        return 0.0f;
    }

    if (transition_.duration <= 0.0f) {
        return 1.0f;
    }

    return std::min(1.0f, transition_.elapsed / transition_.duration);
}

void SceneManager::setTransitionCallback(TransitionCallback callback) {
    transition_.callback = callback;
}

void SceneManager::pauseScenes() {
    paused_ = true;
}

void SceneManager::resumeScenes() {
    paused_ = false;
}

bool SceneManager::areScenesPaused() const {
    return paused_;
}

std::vector<std::string> SceneManager::getRegisteredScenes() const {
    std::vector<std::string> names;
    names.reserve(sceneFactories_.size());

    for (const auto& pair : sceneFactories_) {
        names.push_back(pair.first);
    }

    return names;
}

std::unique_ptr<IScene> SceneManager::createScene(const std::string& sceneName) {
    auto it = sceneFactories_.find(sceneName);
    if (it == sceneFactories_.end()) {
        return nullptr;
    }

    return it->second();
}

bool SceneManager::initializeScene(SceneEntry* entry) {
    if (!entry || !entry->scene) {
        return false;
    }

    if (entry->initialized) {
        return true;
    }

    entry->scene->onEnter();
    entry->initialized = true;
    return true;
}

void SceneManager::cleanupScene(SceneEntry* entry) {
    if (!entry || !entry->scene || !entry->initialized) {
        return;
    }

    entry->scene->onExit();
    entry->initialized = false;
}

void SceneManager::startTransition(const TransitionConfig& config) {
    transition_.active = true;
    transition_.type = config.type;
    transition_.duration = config.duration;
    transition_.elapsed = 0.0f;
    transition_.fadeToBlack = config.fadeToBlack;
}

void SceneManager::updateTransition(float deltaTime) {
    if (!isTransitioning()) {
        return;
    }

    transition_.elapsed += deltaTime;

    if (transition_.elapsed >= transition_.duration) {
        completeTransition();
    }
}

void SceneManager::renderTransition() {
    if (!isTransitioning() || !renderer_) {
        return;
    }

    switch (transition_.type) {
        case TransitionType::Fade: {
            float alpha = getTransitionAlpha();
            Color fadeColor = transition_.fadeToBlack ? Color::Black() : Color::White();
            fadeColor.a = static_cast<uint8_t>(alpha * 255);

            // Render fade overlay
            Rect screenRect(0, 0, 800, 600); // TODO: Get actual screen size
            renderer_->setBlendMode(BlendMode::Alpha);
            renderer_->drawRect(screenRect, fadeColor);
            renderer_->setBlendMode(BlendMode::None);
            break;
        }

        case TransitionType::Slide:
        case TransitionType::Custom:
        default:
            // TODO: Implement other transition types
            break;
    }
}

void SceneManager::completeTransition() {
    transition_.active = false;

    // Call completion callback if set
    if (transition_.callback) {
        transition_.callback();
        transition_.callback = nullptr;
    }
}

float SceneManager::getTransitionAlpha() const {
    if (!isTransitioning()) {
        return 0.0f;
    }

    float progress = getTransitionProgress();

    // Fade in/out curve (fade out, then fade in)
    if (progress <= 0.5f) {
        return progress * 2.0f; // Fade out
    } else {
        return (1.0f - progress) * 2.0f; // Fade in
    }
}

void SceneManager::activateScene(SceneEntry* entry) {
    if (!entry) {
        return;
    }

    entry->active = true;
}

void SceneManager::deactivateScene(SceneEntry* entry) {
    if (!entry) {
        return;
    }

    entry->active = false;
}

} // namespace framework