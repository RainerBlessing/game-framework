#ifndef FRAMEWORK_INPUT_INPUTEVENT_H
#define FRAMEWORK_INPUT_INPUTEVENT_H

#include <cstdint>

namespace framework {

/**
 * @brief Input event types
 */
enum class InputEventType {
    KEY_DOWN,           // Key pressed
    KEY_UP,             // Key released
    MOUSE_BUTTON_DOWN,  // Mouse button pressed
    MOUSE_BUTTON_UP,    // Mouse button released
    MOUSE_MOTION,       // Mouse moved
    MOUSE_WHEEL,        // Mouse wheel scrolled
    CONTROLLER_BUTTON_DOWN, // Controller button pressed
    CONTROLLER_BUTTON_UP,   // Controller button released
    CONTROLLER_AXIS,    // Controller axis moved
    WINDOW_RESIZED,     // Window size changed
    WINDOW_FOCUS_GAINED, // Window gained focus
    WINDOW_FOCUS_LOST,  // Window lost focus
    QUIT,               // Application should quit
    UNKNOWN             // Unknown or unsupported event
};

/**
 * @brief Input device types
 */
enum class InputDevice {
    KEYBOARD,
    MOUSE,
    CONTROLLER,
    WINDOW,
    SYSTEM
};

/**
 * @brief Mouse button constants
 */
enum class MouseButton {
    LEFT = 1,
    MIDDLE = 2,
    RIGHT = 3,
    X1 = 4,
    X2 = 5
};

/**
 * @brief Key modifier flags
 */
enum KeyModifier {
    MOD_NONE = 0x0000,
    MOD_LSHIFT = 0x0001,
    MOD_RSHIFT = 0x0002,
    MOD_LCTRL = 0x0040,
    MOD_RCTRL = 0x0080,
    MOD_LALT = 0x0100,
    MOD_RALT = 0x0200,
    MOD_LGUI = 0x0400,
    MOD_RGUI = 0x0800,
    MOD_NUM = 0x1000,
    MOD_CAPS = 0x2000,
    MOD_MODE = 0x4000,
    MOD_CTRL = (MOD_LCTRL | MOD_RCTRL),
    MOD_SHIFT = (MOD_LSHIFT | MOD_RSHIFT),
    MOD_ALT = (MOD_LALT | MOD_RALT),
    MOD_GUI = (MOD_LGUI | MOD_RGUI)
};

/**
 * @brief Unified input event structure
 *
 * Contains all information needed to describe an input event from any device.
 * Only the relevant fields are used based on the event type.
 */
struct InputEvent {
    InputEventType type;        // Event type
    InputDevice device;         // Source device
    uint32_t timestamp;         // Event timestamp in milliseconds

    // Keyboard/Controller button data
    int32_t keyCode;           // Key/button code (SDL scancode for keyboard)
    uint16_t modifiers;        // Key modifier flags (keyboard only)
    bool repeat;               // True if this is a key repeat event

    // Mouse data
    int32_t mouseX;            // Mouse X position
    int32_t mouseY;            // Mouse Y position
    int32_t mouseRelX;         // Relative mouse X movement
    int32_t mouseRelY;         // Relative mouse Y movement
    MouseButton mouseButton;   // Mouse button
    int32_t wheelX;            // Horizontal wheel movement
    int32_t wheelY;            // Vertical wheel movement

    // Controller data
    int32_t controllerIndex;   // Controller device index
    int32_t controllerAxis;    // Controller axis index
    int16_t axisValue;         // Controller axis value (-32768 to 32767)

    // Window data
    int32_t windowWidth;       // New window width
    int32_t windowHeight;      // New window height

    /**
     * @brief Default constructor
     */
    InputEvent()
        : type(InputEventType::UNKNOWN), device(InputDevice::SYSTEM),
          timestamp(0), keyCode(0), modifiers(0), repeat(false),
          mouseX(0), mouseY(0), mouseRelX(0), mouseRelY(0),
          mouseButton(MouseButton::LEFT), wheelX(0), wheelY(0),
          controllerIndex(0), controllerAxis(0), axisValue(0),
          windowWidth(0), windowHeight(0) {}

    /**
     * @brief Create keyboard event
     */
    static InputEvent createKeyEvent(InputEventType type, int32_t keyCode,
                                   uint16_t modifiers = MOD_NONE, bool repeat = false);

    /**
     * @brief Create mouse button event
     */
    static InputEvent createMouseButtonEvent(InputEventType type, MouseButton button,
                                           int32_t x, int32_t y);

    /**
     * @brief Create mouse motion event
     */
    static InputEvent createMouseMotionEvent(int32_t x, int32_t y,
                                           int32_t relX, int32_t relY);

    /**
     * @brief Create mouse wheel event
     */
    static InputEvent createMouseWheelEvent(int32_t wheelX, int32_t wheelY,
                                          int32_t mouseX, int32_t mouseY);

    /**
     * @brief Create controller button event
     */
    static InputEvent createControllerButtonEvent(InputEventType type, int32_t controller,
                                                int32_t button);

    /**
     * @brief Create controller axis event
     */
    static InputEvent createControllerAxisEvent(int32_t controller, int32_t axis,
                                              int16_t value);

    /**
     * @brief Create window event
     */
    static InputEvent createWindowEvent(InputEventType type, int32_t width = 0, int32_t height = 0);

    /**
     * @brief Create quit event
     */
    static InputEvent createQuitEvent();

    /**
     * @brief Check if this is a keyboard event
     */
    bool isKeyboardEvent() const {
        return device == InputDevice::KEYBOARD;
    }

    /**
     * @brief Check if this is a mouse event
     */
    bool isMouseEvent() const {
        return device == InputDevice::MOUSE;
    }

    /**
     * @brief Check if this is a controller event
     */
    bool isControllerEvent() const {
        return device == InputDevice::CONTROLLER;
    }

    /**
     * @brief Check if this is a window event
     */
    bool isWindowEvent() const {
        return device == InputDevice::WINDOW;
    }
};

} // namespace framework

#endif // FRAMEWORK_INPUT_INPUTEVENT_H