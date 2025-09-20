#include "InputManager.h"
#include "KeyMapper.h"
#include <algorithm>
#include <cstring>

namespace framework {

InputManager::InputManager()
    : nextCallbackId_(1), keyboardState_(nullptr), keyboardStateSize_(0),
      mouseX_(0), mouseY_(0), mouseDeltaX_(0), mouseDeltaY_(0),
      mouseButtonState_(0), previousMouseButtonState_(0),
      joystickEnabled_(false), textInputEnabled_(false),
      relativeMouseMode_(false), initialized_(false),
      keyMapper_(std::unique_ptr<KeyMapper>(new KeyMapper())) {
}

InputManager::~InputManager() {
    shutdown();
}

bool InputManager::initialize(bool enableJoystick) {
    if (initialized_) {
        return true;
    }

    joystickEnabled_ = enableJoystick;

    // Initialize SDL subsystems if not already done
    if (SDL_WasInit(SDL_INIT_EVENTS) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_EVENTS) < 0) {
            return false;
        }
    }

    if (joystickEnabled_) {
        if (SDL_WasInit(SDL_INIT_GAMECONTROLLER) == 0) {
            if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) < 0) {
                // Don't fail completely, just disable joystick support
                joystickEnabled_ = false;
            } else {
                initializeControllers();
            }
        }
    }

    // Get keyboard state
    keyboardState_ = SDL_GetKeyboardState(&keyboardStateSize_);
    if (keyboardStateSize_ > 0) {
        previousKeyState_.resize(keyboardStateSize_, false);
        currentKeyState_.resize(keyboardStateSize_, false);
    }

    initialized_ = true;
    return true;
}

void InputManager::shutdown() {
    if (!initialized_) {
        return;
    }

    cleanupControllers();

    if (textInputEnabled_) {
        SDL_StopTextInput();
        textInputEnabled_ = false;
    }

    if (relativeMouseMode_) {
        SDL_SetRelativeMouseMode(SDL_FALSE);
        relativeMouseMode_ = false;
    }

    clearEvents();
    callbacks_.clear();

    initialized_ = false;
}

int InputManager::pollEvents() {
    if (!initialized_) {
        return 0;
    }

    // Update previous state
    updateKeyboardState();
    updateMouseState();

    SDL_Event sdlEvent;
    int eventCount = 0;

    while (SDL_PollEvent(&sdlEvent)) {
        // Handle controller device events specially
        if (sdlEvent.type == SDL_CONTROLLERDEVICEADDED ||
            sdlEvent.type == SDL_CONTROLLERDEVICEREMOVED) {
            handleControllerDeviceEvent(sdlEvent);
        }

        // Convert to InputEvent and add to queue
        InputEvent inputEvent;
        if (convertSDLEvent(sdlEvent, inputEvent)) {
            eventQueue_.push(inputEvent);
            eventCount++;
        }
    }

    return eventCount;
}

bool InputManager::getNextEvent(InputEvent& event) {
    if (eventQueue_.empty()) {
        return false;
    }

    event = eventQueue_.front();
    eventQueue_.pop();
    return true;
}

bool InputManager::hasEvents() const {
    return !eventQueue_.empty();
}

void InputManager::clearEvents() {
    while (!eventQueue_.empty()) {
        eventQueue_.pop();
    }
}

int InputManager::registerCallback(InputEventCallback callback) {
    int id = nextCallbackId_++;
    callbacks_.emplace_back(id, callback);
    return id;
}

void InputManager::unregisterCallback(int callbackId) {
    auto it = std::find_if(callbacks_.begin(), callbacks_.end(),
                          [callbackId](const std::pair<int, InputEventCallback>& pair) {
                              return pair.first == callbackId;
                          });
    if (it != callbacks_.end()) {
        callbacks_.erase(it);
    }
}

void InputManager::processCallbacks() {
    std::queue<InputEvent> unhandledEvents;

    while (!eventQueue_.empty()) {
        InputEvent event = eventQueue_.front();
        eventQueue_.pop();

        bool handled = false;
        for (const auto& callbackPair : callbacks_) {
            if (callbackPair.second(event)) {
                handled = true;
                break;
            }
        }

        if (!handled) {
            unhandledEvents.push(event);
        }
    }

    // Put unhandled events back
    eventQueue_ = std::move(unhandledEvents);
}

bool InputManager::isKeyPressed(int scancode) const {
    if (!keyboardState_ || scancode < 0 || scancode >= keyboardStateSize_) {
        return false;
    }
    return keyboardState_[scancode] != 0;
}

bool InputManager::isKeyJustPressed(int scancode) const {
    if (scancode < 0 || scancode >= static_cast<int>(currentKeyState_.size())) {
        return false;
    }
    return currentKeyState_[scancode] && !previousKeyState_[scancode];
}

bool InputManager::isKeyJustReleased(int scancode) const {
    if (scancode < 0 || scancode >= static_cast<int>(currentKeyState_.size())) {
        return false;
    }
    return !currentKeyState_[scancode] && previousKeyState_[scancode];
}

void InputManager::getMousePosition(int& x, int& y) const {
    x = mouseX_;
    y = mouseY_;
}

void InputManager::getMouseDelta(int& deltaX, int& deltaY) const {
    deltaX = mouseDeltaX_;
    deltaY = mouseDeltaY_;
}

bool InputManager::isMouseButtonPressed(MouseButton button) const {
    uint32_t buttonMask = SDL_BUTTON(static_cast<int>(button));
    return (mouseButtonState_ & buttonMask) != 0;
}

bool InputManager::isMouseButtonJustPressed(MouseButton button) const {
    uint32_t buttonMask = SDL_BUTTON(static_cast<int>(button));
    return (mouseButtonState_ & buttonMask) != 0 &&
           (previousMouseButtonState_ & buttonMask) == 0;
}

int InputManager::getControllerCount() const {
    return static_cast<int>(controllers_.size());
}

bool InputManager::isControllerButtonPressed(int controller, int button) const {
    if (controller < 0 || controller >= static_cast<int>(controllers_.size()) ||
        !controllers_[controller]) {
        return false;
    }
    return SDL_GameControllerGetButton(controllers_[controller],
                                     static_cast<SDL_GameControllerButton>(button)) != 0;
}

int16_t InputManager::getControllerAxis(int controller, int axis) const {
    if (controller < 0 || controller >= static_cast<int>(controllers_.size()) ||
        !controllers_[controller]) {
        return 0;
    }
    return SDL_GameControllerGetAxis(controllers_[controller],
                                   static_cast<SDL_GameControllerAxis>(axis));
}

void InputManager::setTextInputMode(bool enable) {
    if (enable && !textInputEnabled_) {
        SDL_StartTextInput();
        textInputEnabled_ = true;
    } else if (!enable && textInputEnabled_) {
        SDL_StopTextInput();
        textInputEnabled_ = false;
    }
}

bool InputManager::isTextInputEnabled() const {
    return textInputEnabled_;
}

void InputManager::setRelativeMouseMode(bool enabled) {
    if (SDL_SetRelativeMouseMode(enabled ? SDL_TRUE : SDL_FALSE) == 0) {
        relativeMouseMode_ = enabled;
    }
}

bool InputManager::isRelativeMouseMode() const {
    return relativeMouseMode_;
}

bool InputManager::convertSDLEvent(const SDL_Event& sdlEvent, InputEvent& inputEvent) {
    switch (sdlEvent.type) {
        case SDL_KEYDOWN:
            inputEvent = InputEvent::createKeyEvent(
                InputEventType::KEY_DOWN,
                sdlEvent.key.keysym.scancode,
                sdlEvent.key.keysym.mod,
                sdlEvent.key.repeat != 0
            );
            return true;

        case SDL_KEYUP:
            inputEvent = InputEvent::createKeyEvent(
                InputEventType::KEY_UP,
                sdlEvent.key.keysym.scancode,
                sdlEvent.key.keysym.mod,
                false
            );
            return true;

        case SDL_MOUSEBUTTONDOWN:
            inputEvent = InputEvent::createMouseButtonEvent(
                InputEventType::MOUSE_BUTTON_DOWN,
                static_cast<MouseButton>(sdlEvent.button.button),
                sdlEvent.button.x,
                sdlEvent.button.y
            );
            return true;

        case SDL_MOUSEBUTTONUP:
            inputEvent = InputEvent::createMouseButtonEvent(
                InputEventType::MOUSE_BUTTON_UP,
                static_cast<MouseButton>(sdlEvent.button.button),
                sdlEvent.button.x,
                sdlEvent.button.y
            );
            return true;

        case SDL_MOUSEMOTION:
            inputEvent = InputEvent::createMouseMotionEvent(
                sdlEvent.motion.x,
                sdlEvent.motion.y,
                sdlEvent.motion.xrel,
                sdlEvent.motion.yrel
            );
            return true;

        case SDL_MOUSEWHEEL:
            inputEvent = InputEvent::createMouseWheelEvent(
                sdlEvent.wheel.x,
                sdlEvent.wheel.y,
                mouseX_, mouseY_  // Use current mouse position
            );
            return true;

        case SDL_CONTROLLERBUTTONDOWN:
            inputEvent = InputEvent::createControllerButtonEvent(
                InputEventType::CONTROLLER_BUTTON_DOWN,
                sdlEvent.cbutton.which,
                sdlEvent.cbutton.button
            );
            return true;

        case SDL_CONTROLLERBUTTONUP:
            inputEvent = InputEvent::createControllerButtonEvent(
                InputEventType::CONTROLLER_BUTTON_UP,
                sdlEvent.cbutton.which,
                sdlEvent.cbutton.button
            );
            return true;

        case SDL_CONTROLLERAXISMOTION:
            inputEvent = InputEvent::createControllerAxisEvent(
                sdlEvent.caxis.which,
                sdlEvent.caxis.axis,
                sdlEvent.caxis.value
            );
            return true;

        case SDL_WINDOWEVENT:
            switch (sdlEvent.window.event) {
                case SDL_WINDOWEVENT_RESIZED:
                    inputEvent = InputEvent::createWindowEvent(
                        InputEventType::WINDOW_RESIZED,
                        sdlEvent.window.data1,
                        sdlEvent.window.data2
                    );
                    return true;
                case SDL_WINDOWEVENT_FOCUS_GAINED:
                    inputEvent = InputEvent::createWindowEvent(InputEventType::WINDOW_FOCUS_GAINED);
                    return true;
                case SDL_WINDOWEVENT_FOCUS_LOST:
                    inputEvent = InputEvent::createWindowEvent(InputEventType::WINDOW_FOCUS_LOST);
                    return true;
            }
            break;

        case SDL_QUIT:
            inputEvent = InputEvent::createQuitEvent();
            return true;
    }

    return false; // Event not converted
}

void InputManager::updateKeyboardState() {
    if (!keyboardState_ || currentKeyState_.empty()) {
        return;
    }

    // Copy current to previous
    previousKeyState_ = currentKeyState_;

    // Update current state
    for (int i = 0; i < keyboardStateSize_; ++i) {
        currentKeyState_[i] = (keyboardState_[i] != 0);
    }
}

void InputManager::updateMouseState() {
    previousMouseButtonState_ = mouseButtonState_;

    // Get current mouse state
    mouseButtonState_ = SDL_GetMouseState(&mouseX_, &mouseY_);

    // Get relative motion (this resets the relative counters)
    SDL_GetRelativeMouseState(&mouseDeltaX_, &mouseDeltaY_);
}

void InputManager::initializeControllers() {
    // Open all available controllers
    int numJoysticks = SDL_NumJoysticks();

    for (int i = 0; i < numJoysticks; ++i) {
        if (SDL_IsGameController(i)) {
            SDL_GameController* controller = SDL_GameControllerOpen(i);
            if (controller) {
                controllers_.push_back(controller);
            }
        }
    }
}

void InputManager::cleanupControllers() {
    for (SDL_GameController* controller : controllers_) {
        if (controller) {
            SDL_GameControllerClose(controller);
        }
    }
    controllers_.clear();
}

void InputManager::handleControllerDeviceEvent(const SDL_Event& event) {
    if (event.type == SDL_CONTROLLERDEVICEADDED) {
        int deviceIndex = event.cdevice.which;
        if (SDL_IsGameController(deviceIndex)) {
            SDL_GameController* controller = SDL_GameControllerOpen(deviceIndex);
            if (controller) {
                controllers_.push_back(controller);
            }
        }
    } else if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
        int instanceId = event.cdevice.which;

        // Find and remove the controller
        auto it = std::find_if(controllers_.begin(), controllers_.end(),
                              [instanceId](SDL_GameController* controller) {
                                  return SDL_JoystickInstanceID(
                                      SDL_GameControllerGetJoystick(controller)) == instanceId;
                              });

        if (it != controllers_.end()) {
            SDL_GameControllerClose(*it);
            controllers_.erase(it);
        }
    }
}

} // namespace framework