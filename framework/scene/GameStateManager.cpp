#include "GameStateManager.h"
#include <algorithm>
#include <sstream>

namespace framework {

GameStateManager::GameStateManager()
    : sceneManager_(nullptr), changingState_(false), paused_(false), initialized_(false) {
}

GameStateManager::~GameStateManager() {
    shutdown();
}

bool GameStateManager::initialize(SceneManager* sceneManager) {
    if (!sceneManager) {
        return false;
    }

    sceneManager_ = sceneManager;
    initialized_ = true;
    return true;
}

void GameStateManager::shutdown() {
    if (!initialized_) {
        return;
    }

    // Clear all states
    stateStack_.clear();
    stateConfigs_.clear();

    currentState_.clear();
    previousState_.clear();
    changingState_ = false;

    sceneManager_ = nullptr;
    initialized_ = false;
}

bool GameStateManager::registerState(const GameStateConfig& config) {
    if (!initialized_ || config.id.empty()) {
        return false;
    }

    stateConfigs_[config.id] = config;
    return true;
}

void GameStateManager::unregisterState(const StateId& stateId) {
    if (!initialized_) {
        return;
    }

    // Remove from configs
    stateConfigs_.erase(stateId);

    // Remove from stack if present
    stateStack_.erase(
        std::remove_if(stateStack_.begin(), stateStack_.end(),
                      [&stateId](const StateEntry& entry) {
                          return entry.id == stateId;
                      }),
        stateStack_.end());

    // Update current state if necessary
    if (currentState_ == stateId) {
        currentState_.clear();
    }
    if (previousState_ == stateId) {
        previousState_.clear();
    }
}

bool GameStateManager::changeState(const StateId& stateId, bool immediate) {
    if (!initialized_ || stateId.empty() || changingState_) {
        return false;
    }

    auto configIt = stateConfigs_.find(stateId);
    if (configIt == stateConfigs_.end()) {
        return false;
    }

    const GameStateConfig& config = configIt->second;

    // Check if change is allowed
    if (!canChangeState(currentState_, stateId)) {
        return false;
    }

    changingState_ = true;

    // Notify state change
    StateChangeEvent changeEvent(currentState_, stateId);
    if (onStateChange_) {
        onStateChange_(changeEvent);
        if (changeEvent.cancelled) {
            changingState_ = false;
            return false;
        }
    }

    // Deactivate current state
    if (!currentState_.empty()) {
        auto currentConfigIt = stateConfigs_.find(currentState_);
        if (currentConfigIt != stateConfigs_.end()) {
            deactivateStateScene(currentState_, currentConfigIt->second, immediate);
        }
        notifyStateExit(currentState_);
    }

    // Update state tracking
    previousState_ = currentState_;
    currentState_ = stateId;

    // Activate new state
    if (!activateStateScene(stateId, config, immediate)) {
        changingState_ = false;
        return false;
    }

    notifyStateEnter(stateId);
    changingState_ = false;

    return true;
}

bool GameStateManager::pushState(const StateId& stateId, bool immediate) {
    if (!initialized_ || stateId.empty() || changingState_) {
        return false;
    }

    auto configIt = stateConfigs_.find(stateId);
    if (configIt == stateConfigs_.end()) {
        return false;
    }

    const GameStateConfig& config = configIt->second;

    // Only allow overlay states to be pushed
    if (!config.overlay) {
        return false;
    }

    changingState_ = true;

    // Create state entry
    StateEntry entry(stateId);
    stateStack_.push_back(std::move(entry));

    // Activate overlay state
    if (!activateStateScene(stateId, config, immediate)) {
        stateStack_.pop_back();
        changingState_ = false;
        return false;
    }

    notifyStateEnter(stateId);
    changingState_ = false;

    return true;
}

bool GameStateManager::popState(bool immediate) {
    if (!initialized_ || stateStack_.empty() || changingState_) {
        return false;
    }

    changingState_ = true;

    // Get top state
    const StateEntry& topEntry = stateStack_.back();
    StateId stateId = topEntry.id;

    auto configIt = stateConfigs_.find(stateId);
    if (configIt != stateConfigs_.end()) {
        deactivateStateScene(stateId, configIt->second, immediate);
    }

    notifyStateExit(stateId);

    // Remove from stack
    stateStack_.pop_back();

    changingState_ = false;
    return true;
}

bool GameStateManager::returnToPreviousState(bool immediate) {
    if (previousState_.empty()) {
        return false;
    }

    return changeState(previousState_, immediate);
}

StateId GameStateManager::getCurrentState() const {
    return currentState_;
}

StateId GameStateManager::getPreviousState() const {
    return previousState_;
}

bool GameStateManager::hasState(const StateId& stateId) const {
    return stateConfigs_.find(stateId) != stateConfigs_.end();
}

bool GameStateManager::isChangingState() const {
    return changingState_ || (sceneManager_ && sceneManager_->isTransitioning());
}

void GameStateManager::update(float deltaTime) {
    if (!initialized_ || paused_) {
        return;
    }

    // Scene manager handles the actual updating
    // State manager just tracks high-level state
}

bool GameStateManager::handleEvent(void* event) {
    if (!initialized_ || paused_) {
        return false;
    }

    // Delegate to scene manager
    return sceneManager_ ? sceneManager_->handleEvent(event) : false;
}

void GameStateManager::pauseStates() {
    paused_ = true;
    if (sceneManager_) {
        sceneManager_->pauseScenes();
    }
}

void GameStateManager::resumeStates() {
    paused_ = false;
    if (sceneManager_) {
        sceneManager_->resumeScenes();
    }
}

bool GameStateManager::areStatesPaused() const {
    return paused_;
}

void GameStateManager::setStateEnterCallback(StateEnterCallback callback) {
    onStateEnter_ = callback;
}

void GameStateManager::setStateExitCallback(StateExitCallback callback) {
    onStateExit_ = callback;
}

void GameStateManager::setStateChangeCallback(StateChangeCallback callback) {
    onStateChange_ = callback;
}

std::vector<StateId> GameStateManager::getRegisteredStates() const {
    std::vector<StateId> states;
    states.reserve(stateConfigs_.size());

    for (const auto& pair : stateConfigs_) {
        states.push_back(pair.first);
    }

    return states;
}

const GameStateConfig* GameStateManager::getStateConfig(const StateId& stateId) const {
    auto it = stateConfigs_.find(stateId);
    return (it != stateConfigs_.end()) ? &it->second : nullptr;
}

void GameStateManager::clearPersistentStates() {
    for (auto& entry : stateStack_) {
        entry.persistentScene.reset();
    }
}

bool GameStateManager::reloadState(const StateId& stateId) {
    if (!initialized_ || stateId.empty()) {
        return false;
    }

    // Find and clear persistent scene
    StateEntry* entry = findStateEntry(stateId);
    if (entry && entry->persistentScene) {
        entry->persistentScene.reset();
    }

    // If this is the current state, reload it
    if (currentState_ == stateId) {
        return changeState(stateId, true);
    }

    return true;
}

std::vector<StateId> GameStateManager::getStateStack() const {
    std::vector<StateId> stack;
    stack.reserve(stateStack_.size() + 1);

    // Add current state
    if (!currentState_.empty()) {
        stack.push_back(currentState_);
    }

    // Add overlay states
    for (const auto& entry : stateStack_) {
        stack.push_back(entry.id);
    }

    return stack;
}

std::string GameStateManager::saveState() const {
    std::ostringstream oss;
    oss << currentState_;

    if (!stateStack_.empty()) {
        oss << "|";
        for (size_t i = 0; i < stateStack_.size(); ++i) {
            if (i > 0) oss << ",";
            oss << stateStack_[i].id;
        }
    }

    return oss.str();
}

bool GameStateManager::loadState(const std::string& stateData) {
    if (!initialized_ || stateData.empty()) {
        return false;
    }

    // Simple format: "currentState|overlay1,overlay2,..."
    size_t pipePos = stateData.find('|');
    std::string mainState = (pipePos != std::string::npos) ?
                           stateData.substr(0, pipePos) : stateData;

    // Change to main state
    if (!mainState.empty() && !changeState(mainState, true)) {
        return false;
    }

    // Handle overlay states
    if (pipePos != std::string::npos) {
        std::string overlays = stateData.substr(pipePos + 1);
        std::istringstream iss(overlays);
        std::string overlay;

        while (std::getline(iss, overlay, ',')) {
            if (!overlay.empty()) {
                pushState(overlay, true);
            }
        }
    }

    return true;
}

GameStateManager::StateEntry* GameStateManager::findStateEntry(const StateId& stateId) {
    auto it = std::find_if(stateStack_.begin(), stateStack_.end(),
                          [&stateId](const StateEntry& entry) {
                              return entry.id == stateId;
                          });

    return (it != stateStack_.end()) ? &(*it) : nullptr;
}

bool GameStateManager::createPersistentScene(const StateId& stateId) {
    if (!sceneManager_) {
        return false;
    }

    auto configIt = stateConfigs_.find(stateId);
    if (configIt == stateConfigs_.end() || !configIt->second.persistent) {
        return false;
    }

    StateEntry* entry = findStateEntry(stateId);
    if (!entry) {
        // Create new entry
        StateEntry newEntry(stateId);
        stateStack_.push_back(std::move(newEntry));
        entry = &stateStack_.back();
    }

    if (!entry->persistentScene && !configIt->second.sceneName.empty()) {
        // TODO: Create scene from scene manager factory
        // This would require scene manager to expose scene creation
        return true;
    }

    return entry->persistentScene != nullptr;
}

bool GameStateManager::activateStateScene(const StateId& stateId, const GameStateConfig& config, bool immediate) {
    if (!sceneManager_) {
        return false;
    }

    // For persistent states, use persistent scene
    if (config.persistent) {
        StateEntry* entry = findStateEntry(stateId);
        if (entry && entry->persistentScene) {
            // TODO: Push persistent scene to scene manager
            return true;
        } else {
            return createPersistentScene(stateId);
        }
    }

    // For non-persistent states, use scene name
    if (!config.sceneName.empty()) {
        TransitionConfig transition = immediate ? TransitionConfig() : config.enterTransition;
        if (config.overlay) {
            return sceneManager_->pushScene(config.sceneName, transition);
        } else {
            return sceneManager_->replaceScene(config.sceneName, transition);
        }
    }

    return false;
}

bool GameStateManager::deactivateStateScene(const StateId& stateId, const GameStateConfig& config, bool immediate) {
    if (!sceneManager_) {
        return false;
    }

    // For persistent states, don't remove scene from manager
    if (config.persistent) {
        // TODO: Just deactivate but keep in memory
        return true;
    }

    // For non-persistent overlay states, pop from stack
    if (config.overlay) {
        TransitionConfig transition = immediate ? TransitionConfig() : config.exitTransition;
        return sceneManager_->popScene(transition);
    }

    // For main states, scene replacement handles deactivation
    return true;
}

void GameStateManager::notifyStateEnter(const StateId& stateId) {
    if (onStateEnter_) {
        onStateEnter_(stateId);
    }
}

void GameStateManager::notifyStateExit(const StateId& stateId) {
    if (onStateExit_) {
        onStateExit_(stateId);
    }
}

bool GameStateManager::canChangeState(const StateId& fromState, const StateId& toState) {
    // Basic validation - can be extended with more complex rules
    return !toState.empty() && hasState(toState);
}

} // namespace framework