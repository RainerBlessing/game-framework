#ifndef FRAMEWORK_CORE_ISCENE_H
#define FRAMEWORK_CORE_ISCENE_H

namespace framework {

// Forward declarations
class IRenderer;

/**
 * @brief Abstract base interface for game scenes
 *
 * Scenes represent different states or screens in a game (e.g., menu,
 * gameplay, pause, game over). The SceneManager handles scene transitions
 * and lifecycle management.
 */
class IScene {
public:
    /**
     * @brief Virtual destructor for proper cleanup
     */
    virtual ~IScene() = default;

    /**
     * @brief Called when scene becomes active
     *
     * Initialize scene resources, set up initial state, start animations.
     * This is called when the scene is pushed onto the scene stack or
     * when returning to this scene.
     */
    virtual void onEnter() = 0;

    /**
     * @brief Update scene logic
     *
     * Called once per frame with elapsed time. Update game objects,
     * animations, physics, and scene-specific logic here.
     *
     * @param deltaTime Time elapsed since last update in seconds
     */
    virtual void onUpdate(float deltaTime) = 0;

    /**
     * @brief Render the scene
     *
     * Called once per frame after update. Render all scene visuals.
     * The renderer is provided by the framework.
     *
     * @param renderer Renderer interface for drawing operations
     */
    virtual void onRender(IRenderer* renderer) = 0;

    /**
     * @brief Called when scene becomes inactive
     *
     * Clean up scene-specific resources, save state if needed.
     * This is called when the scene is popped from the stack or
     * when transitioning to another scene.
     */
    virtual void onExit() = 0;

    /**
     * @brief Handle input events for this scene
     *
     * Process scene-specific input. Return true if the event was
     * handled and should not propagate to other scenes.
     *
     * @param event Input event to process
     * @return true if event was handled, false otherwise
     */
    virtual bool handleEvent(void* event) = 0;

    /**
     * @brief Check if scene is paused
     *
     * When paused, the scene's onUpdate() won't be called, but it
     * may still render if visible. Useful for pause overlays.
     *
     * @return true if scene is paused, false otherwise
     */
    virtual bool isPaused() const = 0;

    /**
     * @brief Check if scene is transparent
     *
     * Transparent scenes allow scenes below them in the stack to
     * render. Useful for overlays, HUDs, and pause menus.
     *
     * @return true if scenes below should render, false otherwise
     */
    virtual bool isTransparent() const = 0;

    /**
     * @brief Called when scene is resumed
     *
     * Called when returning to this scene from another scene that
     * was on top of it. Different from onEnter() as the scene was
     * already initialized.
     */
    virtual void onResume() = 0;

    /**
     * @brief Called when scene is paused
     *
     * Called when another scene is pushed on top of this one.
     * The scene remains in memory but may stop updating.
     */
    virtual void onPause() = 0;
};

} // namespace framework

#endif // FRAMEWORK_CORE_ISCENE_H