#ifndef FRAMEWORK_INPUT_INPUTMANAGER_H
#define FRAMEWORK_INPUT_INPUTMANAGER_H

#include "InputEvent.h"
#include <SDL.h>
#include <vector>
#include <queue>
#include <memory>
#include <functional>

namespace framework {

// Forward declarations
class KeyMapper;

/**
 * @brief Callback function type for input event handling
 */
using InputEventCallback = std::function<bool(const InputEvent&)>;

/**
 * @brief Central input management system
 *
 * Handles all input from keyboard, mouse, and controllers. Converts SDL events
 * to unified InputEvent format and distributes them to registered handlers.
 * Supports both polling and event-driven input handling.
 */
class InputManager {
public:
    /**
     * @brief Constructor
     */
    InputManager();

    /**
     * @brief Destructor
     */
    ~InputManager();

    // Disable copy constructor and assignment
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    /**
     * @brief Initialize input system
     * @param enableJoystick Enable joystick/controller support
     * @return true if successful
     */
    bool initialize(bool enableJoystick = true);

    /**
     * @brief Shutdown input system
     */
    void shutdown();

    /**
     * @brief Poll for new input events
     *
     * Processes all SDL events and converts them to InputEvents.
     * Should be called once per frame.
     *
     * @return Number of events processed
     */
    int pollEvents();

    /**
     * @brief Get next event from queue
     *
     * @param event Output event
     * @return true if event was available, false if queue empty
     */
    bool getNextEvent(InputEvent& event);

    /**
     * @brief Check if event queue has events
     * @return true if events are pending
     */
    bool hasEvents() const;

    /**
     * @brief Clear all pending events
     */
    void clearEvents();

    /**
     * @brief Register event callback
     *
     * Callbacks are called in registration order. If a callback returns true,
     * the event is considered handled and processing stops.
     *
     * @param callback Function to call for each event
     * @return Callback ID for unregistering
     */
    int registerCallback(InputEventCallback callback);

    /**
     * @brief Unregister event callback
     * @param callbackId ID returned by registerCallback
     */
    void unregisterCallback(int callbackId);

    /**
     * @brief Process events through callbacks
     *
     * Processes all pending events through registered callbacks.
     * Events handled by callbacks are removed from the queue.
     */
    void processCallbacks();

    // Keyboard state queries
    /**
     * @brief Check if key is currently pressed
     * @param scancode SDL scancode
     * @return true if key is pressed
     */
    bool isKeyPressed(int scancode) const;

    /**
     * @brief Check if key was just pressed this frame
     * @param scancode SDL scancode
     * @return true if key was pressed this frame
     */
    bool isKeyJustPressed(int scancode) const;

    /**
     * @brief Check if key was just released this frame
     * @param scancode SDL scancode
     * @return true if key was released this frame
     */
    bool isKeyJustReleased(int scancode) const;

    // Mouse state queries
    /**
     * @brief Get current mouse position
     * @param x Output X coordinate
     * @param y Output Y coordinate
     */
    void getMousePosition(int& x, int& y) const;

    /**
     * @brief Get mouse movement since last frame
     * @param deltaX Output X movement
     * @param deltaY Output Y movement
     */
    void getMouseDelta(int& deltaX, int& deltaY) const;

    /**
     * @brief Check if mouse button is currently pressed
     * @param button Mouse button
     * @return true if button is pressed
     */
    bool isMouseButtonPressed(MouseButton button) const;

    /**
     * @brief Check if mouse button was just pressed this frame
     * @param button Mouse button
     * @return true if button was pressed this frame
     */
    bool isMouseButtonJustPressed(MouseButton button) const;

    // Controller state queries
    /**
     * @brief Get number of connected controllers
     * @return Controller count
     */
    int getControllerCount() const;

    /**
     * @brief Check if controller button is pressed
     * @param controller Controller index
     * @param button Button index
     * @return true if button is pressed
     */
    bool isControllerButtonPressed(int controller, int button) const;

    /**
     * @brief Get controller axis value
     * @param controller Controller index
     * @param axis Axis index
     * @return Axis value (-32768 to 32767)
     */
    int16_t getControllerAxis(int controller, int axis) const;

    /**
     * @brief Enable/disable text input mode
     * @param enable true to enable text input
     */
    void setTextInputMode(bool enable);

    /**
     * @brief Check if text input mode is enabled
     * @return true if text input is enabled
     */
    bool isTextInputEnabled() const;

    /**
     * @brief Set relative mouse mode (captures mouse)
     * @param enabled true to enable relative mode
     */
    void setRelativeMouseMode(bool enabled);

    /**
     * @brief Check if relative mouse mode is enabled
     * @return true if relative mouse mode is active
     */
    bool isRelativeMouseMode() const;

    /**
     * @brief Get key mapper for configuration
     * @return Pointer to key mapper (not owned)
     */
    KeyMapper* getKeyMapper() const { return keyMapper_.get(); }

private:
    /**
     * @brief Convert SDL event to InputEvent
     * @param sdlEvent SDL event
     * @param inputEvent Output input event
     * @return true if conversion successful
     */
    bool convertSDLEvent(const SDL_Event& sdlEvent, InputEvent& inputEvent);

    /**
     * @brief Update keyboard state tracking
     */
    void updateKeyboardState();

    /**
     * @brief Update mouse state tracking
     */
    void updateMouseState();

    /**
     * @brief Initialize controllers
     */
    void initializeControllers();

    /**
     * @brief Cleanup controllers
     */
    void cleanupControllers();

    /**
     * @brief Handle controller device events
     */
    void handleControllerDeviceEvent(const SDL_Event& event);

    // Event queue and callbacks
    std::queue<InputEvent> eventQueue_;
    std::vector<std::pair<int, InputEventCallback>> callbacks_;
    int nextCallbackId_;

    // State tracking
    const uint8_t* keyboardState_;
    int keyboardStateSize_;
    std::vector<bool> previousKeyState_;
    std::vector<bool> currentKeyState_;

    int mouseX_, mouseY_;
    int mouseDeltaX_, mouseDeltaY_;
    uint32_t mouseButtonState_;
    uint32_t previousMouseButtonState_;

    // Controller state
    std::vector<SDL_GameController*> controllers_;
    bool joystickEnabled_;

    // Input modes
    bool textInputEnabled_;
    bool relativeMouseMode_;
    bool initialized_;

    // Key mapping
    std::unique_ptr<KeyMapper> keyMapper_;
};

} // namespace framework

#endif // FRAMEWORK_INPUT_INPUTMANAGER_H