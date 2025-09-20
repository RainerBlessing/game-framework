#include "InputEvent.h"
#include <SDL.h>

namespace framework {

InputEvent InputEvent::createKeyEvent(InputEventType type, int32_t keyCode,
                                    uint16_t modifiers, bool repeat) {
    InputEvent event;
    event.type = type;
    event.device = InputDevice::KEYBOARD;
    event.timestamp = SDL_GetTicks();
    event.keyCode = keyCode;
    event.modifiers = modifiers;
    event.repeat = repeat;
    return event;
}

InputEvent InputEvent::createMouseButtonEvent(InputEventType type, MouseButton button,
                                            int32_t x, int32_t y) {
    InputEvent event;
    event.type = type;
    event.device = InputDevice::MOUSE;
    event.timestamp = SDL_GetTicks();
    event.mouseButton = button;
    event.mouseX = x;
    event.mouseY = y;
    return event;
}

InputEvent InputEvent::createMouseMotionEvent(int32_t x, int32_t y,
                                            int32_t relX, int32_t relY) {
    InputEvent event;
    event.type = InputEventType::MOUSE_MOTION;
    event.device = InputDevice::MOUSE;
    event.timestamp = SDL_GetTicks();
    event.mouseX = x;
    event.mouseY = y;
    event.mouseRelX = relX;
    event.mouseRelY = relY;
    return event;
}

InputEvent InputEvent::createMouseWheelEvent(int32_t wheelX, int32_t wheelY,
                                           int32_t mouseX, int32_t mouseY) {
    InputEvent event;
    event.type = InputEventType::MOUSE_WHEEL;
    event.device = InputDevice::MOUSE;
    event.timestamp = SDL_GetTicks();
    event.wheelX = wheelX;
    event.wheelY = wheelY;
    event.mouseX = mouseX;
    event.mouseY = mouseY;
    return event;
}

InputEvent InputEvent::createControllerButtonEvent(InputEventType type, int32_t controller,
                                                 int32_t button) {
    InputEvent event;
    event.type = type;
    event.device = InputDevice::CONTROLLER;
    event.timestamp = SDL_GetTicks();
    event.controllerIndex = controller;
    event.keyCode = button; // Reuse keyCode for controller button
    return event;
}

InputEvent InputEvent::createControllerAxisEvent(int32_t controller, int32_t axis,
                                               int16_t value) {
    InputEvent event;
    event.type = InputEventType::CONTROLLER_AXIS;
    event.device = InputDevice::CONTROLLER;
    event.timestamp = SDL_GetTicks();
    event.controllerIndex = controller;
    event.controllerAxis = axis;
    event.axisValue = value;
    return event;
}

InputEvent InputEvent::createWindowEvent(InputEventType type, int32_t width, int32_t height) {
    InputEvent event;
    event.type = type;
    event.device = InputDevice::WINDOW;
    event.timestamp = SDL_GetTicks();
    event.windowWidth = width;
    event.windowHeight = height;
    return event;
}

InputEvent InputEvent::createQuitEvent() {
    InputEvent event;
    event.type = InputEventType::QUIT;
    event.device = InputDevice::SYSTEM;
    event.timestamp = SDL_GetTicks();
    return event;
}

} // namespace framework