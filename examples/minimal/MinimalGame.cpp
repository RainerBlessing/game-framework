#include "MinimalGame.h"
#include "../../framework/input/InputEvent.h"
#include <iostream>
#include <cmath>
#include <SDL2/SDL.h>

MinimalGame::MinimalGame()
    : framework::Game(createGameConfig()),
      colorTransition_(0.0f),
      showInstructions_(true),
      instructionTimer_(0.0f) {
}

MinimalGame::~MinimalGame() {
    // Destructor - cleanup is handled by onCleanup()
}

bool MinimalGame::onInitialize() {
    // This method is called once after the framework initializes
    std::cout << "=== Minimal Game Example ===" << std::endl;
    std::cout << "Initializing minimal game..." << std::endl;

    // Print some basic information about the framework
    std::cout << "Window size: " << getConfig().windowWidth << "x" << getConfig().windowHeight << std::endl;
    std::cout << "Target FPS: " << getConfig().targetFPS << std::endl;
    std::cout << "Renderer: " << (getRenderer() ? "Available" : "Not available") << std::endl;

    // Initialize our simple game state
    colorTransition_ = 0.0f;
    showInstructions_ = true;
    instructionTimer_ = 0.0f;

    std::cout << "Minimal game initialized successfully!" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;
    std::cout << "  SPACE - Toggle instructions" << std::endl;
    std::cout << "  F11 - Toggle fullscreen" << std::endl;
    std::cout << "  R - Reset color animation" << std::endl;
    std::cout << "  H - Show help" << std::endl;
    std::cout << "  Mouse - Click to see coordinates" << std::endl;

    return true; // Return true to continue, false to exit
}

void MinimalGame::onUpdate(float deltaTime) {
    // This method is called every frame to update game logic

    // Process input events first
    processInput();

    // Animate the background color by cycling through hues
    colorTransition_ += deltaTime * 0.5f; // 0.5 cycles per second
    if (colorTransition_ >= 1.0f) {
        colorTransition_ -= 1.0f;
    }

    // Update instruction display timer
    instructionTimer_ += deltaTime;
    if (instructionTimer_ >= 5.0f && showInstructions_) {
        // Auto-hide instructions after 5 seconds
        showInstructions_ = false;
    }
}

void MinimalGame::onRender() {
    // This method is called every frame to draw the game

    // Get the renderer to draw with
    framework::IRenderer* renderer = getRenderer();
    if (!renderer) {
        return; // No renderer available
    }

    // Calculate animated background color
    // Use HSV to RGB conversion for smooth color transitions
    float hue = colorTransition_ * 360.0f; // 0-360 degrees
    float saturation = 0.3f; // Low saturation for subtle colors
    float value = 0.2f; // Dark colors

    // Simple HSV to RGB conversion
    float c = value * saturation;
    float x = c * (1.0f - std::abs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));
    float m = value - c;

    float r, g, b;
    if (hue < 60.0f) {
        r = c; g = x; b = 0;
    } else if (hue < 120.0f) {
        r = x; g = c; b = 0;
    } else if (hue < 180.0f) {
        r = 0; g = c; b = x;
    } else if (hue < 240.0f) {
        r = 0; g = x; b = c;
    } else if (hue < 300.0f) {
        r = x; g = 0; b = c;
    } else {
        r = c; g = 0; b = x;
    }

    // Convert to 0-255 range and create color
    framework::Color bgColor(
        static_cast<int>((r + m) * 255),
        static_cast<int>((g + m) * 255),
        static_cast<int>((b + m) * 255)
    );

    // Clear the screen with animated background color
    renderer->clear(bgColor);

    // Draw some simple shapes to demonstrate rendering
    int windowWidth = getConfig().windowWidth;
    int windowHeight = getConfig().windowHeight;

    // Draw a white rectangle in the center
    framework::Rect centerRect(
        windowWidth / 4,     // x
        windowHeight / 4,    // y
        windowWidth / 2,     // width
        windowHeight / 2     // height
    );
    renderer->drawRect(centerRect, framework::Color::White());

    // Draw a border around the rectangle
    framework::Rect borderRect(
        centerRect.x - 2,
        centerRect.y - 2,
        centerRect.width + 4,
        centerRect.height + 4
    );
    renderer->drawRect(borderRect, framework::Color::Black());

    // Draw some colored squares in the corners
    int squareSize = 50;

    // Top-left: Red
    renderer->drawRect(
        framework::Rect(10, 10, squareSize, squareSize),
        framework::Color::Red()
    );

    // Top-right: Green
    renderer->drawRect(
        framework::Rect(windowWidth - squareSize - 10, 10, squareSize, squareSize),
        framework::Color::Green()
    );

    // Bottom-left: Blue
    renderer->drawRect(
        framework::Rect(10, windowHeight - squareSize - 10, squareSize, squareSize),
        framework::Color::Blue()
    );

    // Bottom-right: Yellow (custom color)
    renderer->drawRect(
        framework::Rect(windowWidth - squareSize - 10, windowHeight - squareSize - 10, squareSize, squareSize),
        framework::Color(255, 255, 0) // Yellow: Red + Green
    );

    // Show instructions if enabled
    if (showInstructions_) {
        // Draw a semi-transparent overlay for instructions
        framework::Rect overlayRect(
            windowWidth / 2 - 150,
            windowHeight - 120,
            300,
            100
        );

        // Draw instruction background (dark gray with some transparency effect)
        renderer->drawRect(overlayRect, framework::Color(50, 50, 50));

        // Note: Text rendering would require additional text rendering system
        // For this minimal example, we just show the colored overlay
        // In a full implementation, you would draw text here explaining the controls
    }
}

bool MinimalGame::onHandleEvent(void* event) {
    // This method is called for input events that weren't handled by the framework

    // Note: In a real implementation, you would cast the event to the appropriate type
    // (SDL_Event*, wxEvent*, etc.) and handle specific input events

    // For this minimal example, we'll just show that the method is called
    // The framework's input system will handle common events like ESC to quit

    return false; // Return false to let the framework handle the event
}

void MinimalGame::onCleanup() {
    // This method is called once before shutdown
    std::cout << "Cleaning up minimal game..." << std::endl;
    std::cout << "Game ran for approximately " << instructionTimer_ << " seconds" << std::endl;
    std::cout << "Thanks for trying the minimal game example!" << std::endl;
}

void MinimalGame::onResize(int width, int height) {
    // This method is called when the window is resized
    std::cout << "Window resized to: " << width << "x" << height << std::endl;

    // You could update game state based on new window size
    // For example, adjust UI element positions or update render targets
}

void MinimalGame::onFocusChanged(bool hasFocus) {
    // This method is called when the window gains or loses focus
    if (hasFocus) {
        std::cout << "Window gained focus - game resumed" << std::endl;
    } else {
        std::cout << "Window lost focus - game may pause" << std::endl;
    }

    // You could pause/resume game logic or audio based on focus
    // The framework may automatically pause rendering when focus is lost
}

framework::GameConfig MinimalGame::createGameConfig() {
    // Create and configure the game settings
    framework::GameConfig config;

    // Window settings
    config.title = "Minimal Game Example";
    config.windowWidth = 800;
    config.windowHeight = 600;

    // Performance settings
    config.targetFPS = 60;
    config.vsyncEnabled = true;

    // Window behavior
    config.fullscreen = false;
    config.resizable = true;

    // File paths
    config.configFile = "minimal_game.conf";
    config.assetsPath = "assets";

    return config;
}

void MinimalGame::processInput() {
    // Process input events from the framework's input manager
    framework::InputManager* inputManager = getInputManager();
    if (!inputManager) {
        return; // No input manager available
    }

    // Process all pending input events
    framework::InputEvent event;
    while (inputManager->getNextEvent(event)) {
        // Handle different types of input events
        switch (event.type) {
            case framework::InputEventType::KEY_DOWN:
                // Handle key press events
                switch (event.keyCode) {
                    case SDL_SCANCODE_ESCAPE:
                        // ESC key: Quit the game
                        std::cout << "ESC pressed - quitting game" << std::endl;
                        quit();
                        break;

                    case SDL_SCANCODE_SPACE:
                        // SPACE key: Toggle instructions
                        showInstructions_ = !showInstructions_;
                        instructionTimer_ = 0.0f; // Reset timer when manually toggled
                        std::cout << "SPACE pressed - instructions "
                                  << (showInstructions_ ? "shown" : "hidden") << std::endl;
                        break;

                    case SDL_SCANCODE_F11:
                        // F11 key: Toggle fullscreen
                        std::cout << "F11 pressed - toggling fullscreen" << std::endl;
                        toggleFullscreen();
                        break;

                    case SDL_SCANCODE_R:
                        // R key: Reset color animation (bonus feature)
                        colorTransition_ = 0.0f;
                        std::cout << "R pressed - reset color animation" << std::endl;
                        break;

                    case SDL_SCANCODE_H:
                        // H key: Show help (bonus feature)
                        std::cout << "\n=== Help ===" << std::endl;
                        std::cout << "ESC - Quit game" << std::endl;
                        std::cout << "SPACE - Toggle instructions" << std::endl;
                        std::cout << "F11 - Toggle fullscreen" << std::endl;
                        std::cout << "R - Reset color animation" << std::endl;
                        std::cout << "H - Show this help" << std::endl;
                        std::cout << "============\n" << std::endl;
                        break;

                    default:
                        // For debugging: show unknown key presses
                        std::cout << "Key pressed: scancode " << event.keyCode << std::endl;
                        break;
                }
                break;

            case framework::InputEventType::KEY_UP:
                // Handle key release events if needed
                // For this simple example, we only care about key presses
                break;

            case framework::InputEventType::MOUSE_BUTTON_DOWN:
                // Handle mouse clicks
                std::cout << "Mouse button " << static_cast<int>(event.mouseButton)
                          << " clicked at (" << event.mouseX << ", " << event.mouseY << ")" << std::endl;
                break;

            case framework::InputEventType::QUIT:
                // Handle quit events (window close button, Alt+F4, etc.)
                std::cout << "Quit event received" << std::endl;
                quit();
                break;

            default:
                // Ignore other event types for this simple example
                break;
        }
    }
}