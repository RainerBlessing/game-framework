#ifndef FRAMEWORK_SCENE_SCENEMANAGER_H
#define FRAMEWORK_SCENE_SCENEMANAGER_H

#include "core/IScene.h"
#include "rendering/IRenderer.h"
#include <memory>
#include <stack>
#include <vector>
#include <string>
#include <map>
#include <functional>

namespace framework {

/**
 * @brief Scene transition types
 */
enum class TransitionType {
    None,           // Immediate transition
    Fade,           // Fade in/out
    Slide,          // Slide transition
    Custom          // Custom transition effect
};

/**
 * @brief Scene transition configuration
 */
struct TransitionConfig {
    TransitionType type;
    float duration;         // Transition duration in seconds
    bool fadeToBlack;       // For fade transitions

    TransitionConfig(TransitionType t = TransitionType::None, float d = 0.0f, bool fade = true)
        : type(t), duration(d), fadeToBlack(fade) {}
};

/**
 * @brief Scene factory function type
 */
using SceneFactory = std::function<std::unique_ptr<IScene>()>;

/**
 * @brief Scene transition callback function type
 */
using TransitionCallback = std::function<void()>;

/**
 * @brief Scene management system
 *
 * Manages the scene stack, handles scene lifecycle, and provides
 * scene transitions. Supports both stack-based scene management
 * (for overlays, menus) and direct scene switching.
 */
class SceneManager {
public:
    /**
     * @brief Constructor
     */
    SceneManager();

    /**
     * @brief Destructor
     */
    ~SceneManager();

    /**
     * @brief Initialize scene manager
     * @param renderer Renderer instance for scene rendering
     * @return true if successful
     */
    bool initialize(IRenderer* renderer);

    /**
     * @brief Shutdown scene manager
     */
    void shutdown();

    /**
     * @brief Register a scene factory
     * @param sceneName Scene identifier
     * @param factory Function to create scene instance
     */
    void registerScene(const std::string& sceneName, SceneFactory factory);

    /**
     * @brief Unregister a scene factory
     * @param sceneName Scene identifier
     */
    void unregisterScene(const std::string& sceneName);

    /**
     * @brief Push scene onto stack
     * @param sceneName Scene identifier
     * @param config Transition configuration
     * @return true if successful
     */
    bool pushScene(const std::string& sceneName, const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Push scene instance onto stack
     * @param scene Scene instance (ownership transferred)
     * @param config Transition configuration
     * @return true if successful
     */
    bool pushScene(std::unique_ptr<IScene> scene, const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Pop current scene from stack
     * @param config Transition configuration
     * @return true if successful
     */
    bool popScene(const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Replace current scene (pop + push)
     * @param sceneName Scene identifier
     * @param config Transition configuration
     * @return true if successful
     */
    bool replaceScene(const std::string& sceneName, const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Replace current scene with instance
     * @param scene Scene instance (ownership transferred)
     * @param config Transition configuration
     * @return true if successful
     */
    bool replaceScene(std::unique_ptr<IScene> scene, const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Clear all scenes from stack
     * @param config Transition configuration
     */
    void clearScenes(const TransitionConfig& config = TransitionConfig());

    /**
     * @brief Get current (top) scene
     * @return Pointer to current scene or nullptr
     */
    IScene* getCurrentScene() const;

    /**
     * @brief Get scene at stack index
     * @param index Index from top (0 = top scene)
     * @return Pointer to scene or nullptr
     */
    IScene* getScene(size_t index) const;

    /**
     * @brief Get number of scenes in stack
     * @return Scene count
     */
    size_t getSceneCount() const;

    /**
     * @brief Check if scene stack is empty
     * @return true if no scenes
     */
    bool isEmpty() const;

    /**
     * @brief Update scene manager and current scene
     * @param deltaTime Time since last update
     */
    void update(float deltaTime);

    /**
     * @brief Render current scene(s)
     */
    void render();

    /**
     * @brief Handle input events
     * @param event Input event
     * @return true if event was handled
     */
    bool handleEvent(void* event);

    /**
     * @brief Check if scene is registered
     * @param sceneName Scene identifier
     * @return true if scene factory exists
     */
    bool isSceneRegistered(const std::string& sceneName) const;

    /**
     * @brief Check if transition is in progress
     * @return true if transitioning
     */
    bool isTransitioning() const;

    /**
     * @brief Get current transition progress (0.0 - 1.0)
     * @return Transition progress
     */
    float getTransitionProgress() const;

    /**
     * @brief Set transition callback
     * @param callback Function to call when transition completes
     */
    void setTransitionCallback(TransitionCallback callback);

    /**
     * @brief Pause all scenes
     */
    void pauseScenes();

    /**
     * @brief Resume all scenes
     */
    void resumeScenes();

    /**
     * @brief Check if scenes are paused
     * @return true if paused
     */
    bool areScenesPaused() const;

    /**
     * @brief Get list of registered scene names
     * @return Vector of scene names
     */
    std::vector<std::string> getRegisteredScenes() const;

private:
    /**
     * @brief Scene entry in the stack
     */
    struct SceneEntry {
        std::unique_ptr<IScene> scene;
        std::string name;
        bool active;
        bool initialized;

        SceneEntry(std::unique_ptr<IScene> s, const std::string& n)
            : scene(std::move(s)), name(n), active(false), initialized(false) {}
    };

    /**
     * @brief Transition state
     */
    struct TransitionState {
        bool active;
        TransitionType type;
        float duration;
        float elapsed;
        bool fadeToBlack;
        TransitionCallback callback;

        TransitionState() : active(false), type(TransitionType::None),
                          duration(0.0f), elapsed(0.0f), fadeToBlack(true) {}
    };

    IRenderer* renderer_;
    std::vector<std::unique_ptr<SceneEntry>> sceneStack_;
    std::map<std::string, SceneFactory> sceneFactories_;
    TransitionState transition_;
    bool paused_;
    bool initialized_;

    /**
     * @brief Create scene from factory
     * @param sceneName Scene identifier
     * @return Scene instance or nullptr
     */
    std::unique_ptr<IScene> createScene(const std::string& sceneName);

    /**
     * @brief Initialize scene entry
     * @param entry Scene entry to initialize
     * @return true if successful
     */
    bool initializeScene(SceneEntry* entry);

    /**
     * @brief Cleanup scene entry
     * @param entry Scene entry to cleanup
     */
    void cleanupScene(SceneEntry* entry);

    /**
     * @brief Start transition
     * @param config Transition configuration
     */
    void startTransition(const TransitionConfig& config);

    /**
     * @brief Update transition state
     * @param deltaTime Time since last update
     */
    void updateTransition(float deltaTime);

    /**
     * @brief Render transition effect
     */
    void renderTransition();

    /**
     * @brief Complete current transition
     */
    void completeTransition();

    /**
     * @brief Get transition alpha value
     * @return Alpha value for fade effects (0.0 - 1.0)
     */
    float getTransitionAlpha() const;

    /**
     * @brief Activate scene
     * @param entry Scene entry to activate
     */
    void activateScene(SceneEntry* entry);

    /**
     * @brief Deactivate scene
     * @param entry Scene entry to deactivate
     */
    void deactivateScene(SceneEntry* entry);
};

} // namespace framework

#endif // FRAMEWORK_SCENE_SCENEMANAGER_H