#ifndef FRAMEWORK_SCENE_GAMESTATEMANAGER_H
#define FRAMEWORK_SCENE_GAMESTATEMANAGER_H

#include "SceneManager.h"
#include "SceneTransition.h"
#include <string>
#include <map>
#include <memory>
#include <vector>
#include <functional>

namespace framework {

/**
 * @brief Game state identifier type
 */
using StateId = std::string;

/**
 * @brief Game state configuration
 */
struct GameStateConfig {
    StateId id;                     // State identifier
    std::string sceneName;          // Associated scene name
    TransitionConfig enterTransition;  // Transition when entering
    TransitionConfig exitTransition;   // Transition when leaving
    bool persistent;                // Keep scene loaded when not active
    bool overlay;                   // Render over previous state

    GameStateConfig(const StateId& stateId = "",
                   const std::string& scene = "")
        : id(stateId), sceneName(scene), persistent(false), overlay(false) {}

    /**
     * @brief Set enter transition
     * @param config Transition configuration
     * @return Reference for chaining
     */
    GameStateConfig& setEnterTransition(const TransitionConfig& config) {
        enterTransition = config;
        return *this;
    }

    /**
     * @brief Set exit transition
     * @param config Transition configuration
     * @return Reference for chaining
     */
    GameStateConfig& setExitTransition(const TransitionConfig& config) {
        exitTransition = config;
        return *this;
    }

    /**
     * @brief Make state persistent
     * @param isPersistent Whether to keep scene loaded
     * @return Reference for chaining
     */
    GameStateConfig& setPersistent(bool isPersistent) {
        persistent = isPersistent;
        return *this;
    }

    /**
     * @brief Make state an overlay
     * @param isOverlay Whether to render over previous state
     * @return Reference for chaining
     */
    GameStateConfig& setOverlay(bool isOverlay) {
        overlay = isOverlay;
        return *this;
    }
};

/**
 * @brief State change event data
 */
struct StateChangeEvent {
    StateId fromState;
    StateId toState;
    bool cancelled;

    StateChangeEvent(const StateId& from, const StateId& to)
        : fromState(from), toState(to), cancelled(false) {}
};

/**
 * @brief State event callback types
 */
using StateEnterCallback = std::function<void(const StateId&)>;
using StateExitCallback = std::function<void(const StateId&)>;
using StateChangeCallback = std::function<void(const StateChangeEvent&)>;

/**
 * @brief High-level game state management system
 *
 * Provides a higher-level abstraction over SceneManager for managing
 * game states like menu, gameplay, pause, settings, etc. Handles
 * state transitions, persistence, and overlay states.
 */
class GameStateManager {
public:
    /**
     * @brief Constructor
     */
    GameStateManager();

    /**
     * @brief Destructor
     */
    ~GameStateManager();

    /**
     * @brief Initialize with scene manager
     * @param sceneManager Scene manager instance
     * @return true if successful
     */
    bool initialize(SceneManager* sceneManager);

    /**
     * @brief Shutdown state manager
     */
    void shutdown();

    /**
     * @brief Register a game state
     * @param config State configuration
     * @return true if successful
     */
    bool registerState(const GameStateConfig& config);

    /**
     * @brief Unregister a game state
     * @param stateId State identifier
     */
    void unregisterState(const StateId& stateId);

    /**
     * @brief Change to new state
     * @param stateId Target state identifier
     * @param immediate Skip transition if true
     * @return true if successful
     */
    bool changeState(const StateId& stateId, bool immediate = false);

    /**
     * @brief Push state as overlay
     * @param stateId State identifier
     * @param immediate Skip transition if true
     * @return true if successful
     */
    bool pushState(const StateId& stateId, bool immediate = false);

    /**
     * @brief Pop current overlay state
     * @param immediate Skip transition if true
     * @return true if successful
     */
    bool popState(bool immediate = false);

    /**
     * @brief Return to previous state
     * @param immediate Skip transition if true
     * @return true if successful
     */
    bool returnToPreviousState(bool immediate = false);

    /**
     * @brief Get current state ID
     * @return Current state identifier
     */
    StateId getCurrentState() const;

    /**
     * @brief Get previous state ID
     * @return Previous state identifier
     */
    StateId getPreviousState() const;

    /**
     * @brief Check if state exists
     * @param stateId State identifier
     * @return true if state is registered
     */
    bool hasState(const StateId& stateId) const;

    /**
     * @brief Check if currently changing states
     * @return true if transition in progress
     */
    bool isChangingState() const;

    /**
     * @brief Update state manager
     * @param deltaTime Time since last update
     */
    void update(float deltaTime);

    /**
     * @brief Handle input events
     * @param event Input event
     * @return true if event was handled
     */
    bool handleEvent(void* event);

    /**
     * @brief Pause all states
     */
    void pauseStates();

    /**
     * @brief Resume all states
     */
    void resumeStates();

    /**
     * @brief Check if states are paused
     * @return true if paused
     */
    bool areStatesPaused() const;

    /**
     * @brief Set state enter callback
     * @param callback Function to call when entering states
     */
    void setStateEnterCallback(StateEnterCallback callback);

    /**
     * @brief Set state exit callback
     * @param callback Function to call when exiting states
     */
    void setStateExitCallback(StateExitCallback callback);

    /**
     * @brief Set state change callback
     * @param callback Function to call before state changes
     */
    void setStateChangeCallback(StateChangeCallback callback);

    /**
     * @brief Get list of registered states
     * @return Vector of state IDs
     */
    std::vector<StateId> getRegisteredStates() const;

    /**
     * @brief Get state configuration
     * @param stateId State identifier
     * @return Pointer to config or nullptr
     */
    const GameStateConfig* getStateConfig(const StateId& stateId) const;

    /**
     * @brief Clear all persistent states
     */
    void clearPersistentStates();

    /**
     * @brief Force reload of state scene
     * @param stateId State identifier
     * @return true if successful
     */
    bool reloadState(const StateId& stateId);

    /**
     * @brief Get state stack (for overlays)
     * @return Vector of active state IDs
     */
    std::vector<StateId> getStateStack() const;

    /**
     * @brief Save current state to string
     * @return Serialized state data
     */
    std::string saveState() const;

    /**
     * @brief Load state from string
     * @param stateData Serialized state data
     * @return true if successful
     */
    bool loadState(const std::string& stateData);

private:
    /**
     * @brief State entry in the stack
     */
    struct StateEntry {
        StateId id;
        std::unique_ptr<IScene> persistentScene;
        bool active;

        StateEntry(const StateId& stateId) : id(stateId), active(false) {}
    };

    SceneManager* sceneManager_;
    std::map<StateId, GameStateConfig> stateConfigs_;
    std::vector<StateEntry> stateStack_;
    StateId currentState_;
    StateId previousState_;
    bool changingState_;
    bool paused_;
    bool initialized_;

    // Event callbacks
    StateEnterCallback onStateEnter_;
    StateExitCallback onStateExit_;
    StateChangeCallback onStateChange_;

    /**
     * @brief Find state entry in stack
     * @param stateId State identifier
     * @return Pointer to entry or nullptr
     */
    StateEntry* findStateEntry(const StateId& stateId);

    /**
     * @brief Create persistent scene for state
     * @param stateId State identifier
     * @return true if successful
     */
    bool createPersistentScene(const StateId& stateId);

    /**
     * @brief Activate state scene
     * @param stateId State identifier
     * @param config State configuration
     * @param immediate Skip transition
     * @return true if successful
     */
    bool activateStateScene(const StateId& stateId, const GameStateConfig& config, bool immediate);

    /**
     * @brief Deactivate state scene
     * @param stateId State identifier
     * @param config State configuration
     * @param immediate Skip transition
     * @return true if successful
     */
    bool deactivateStateScene(const StateId& stateId, const GameStateConfig& config, bool immediate);

    /**
     * @brief Notify state enter
     * @param stateId State identifier
     */
    void notifyStateEnter(const StateId& stateId);

    /**
     * @brief Notify state exit
     * @param stateId State identifier
     */
    void notifyStateExit(const StateId& stateId);

    /**
     * @brief Check if state change is allowed
     * @param fromState Current state
     * @param toState Target state
     * @return true if change is allowed
     */
    bool canChangeState(const StateId& fromState, const StateId& toState);
};

} // namespace framework

#endif // FRAMEWORK_SCENE_GAMESTATEMANAGER_H