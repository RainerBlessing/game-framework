#ifndef FRAMEWORK_RENDERING_IRENDERER_H
#define FRAMEWORK_RENDERING_IRENDERER_H

#include <cstdint>

namespace framework {

// Forward declarations
class Surface;

/**
 * @brief Color representation with RGBA components
 */
struct Color {
    uint8_t r, g, b, a;

    Color(uint8_t red = 0, uint8_t green = 0, uint8_t blue = 0, uint8_t alpha = 255)
        : r(red), g(green), b(blue), a(alpha) {}

    static Color Black() { return Color(0, 0, 0); }
    static Color White() { return Color(255, 255, 255); }
    static Color Red() { return Color(255, 0, 0); }
    static Color Green() { return Color(0, 255, 0); }
    static Color Blue() { return Color(0, 0, 255); }
    static Color Yellow() { return Color(255, 255, 0); }
};

/**
 * @brief Blend mode enumeration for rendering operations
 */
enum class BlendMode {
    None,       // No blending
    Alpha,      // Alpha blending
    Add,        // Additive blending
    Multiply    // Multiplicative blending
};

/**
 * @brief Rectangle representation for rendering operations
 */
struct Rect {
    int x, y, width, height;

    Rect(int x = 0, int y = 0, int w = 0, int h = 0)
        : x(x), y(y), width(w), height(h) {}
};

/**
 * @brief Point representation for 2D coordinates
 */
struct Point {
    int x, y;

    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

/**
 * @brief Abstract renderer interface
 *
 * Provides platform-independent rendering operations. Concrete implementations
 * handle the actual rendering using specific graphics APIs (SDL2, OpenGL, etc.)
 */
class IRenderer {
public:
    /**
     * @brief Virtual destructor for proper cleanup
     */
    virtual ~IRenderer() = default;

    /**
     * @brief Clear the screen with specified color
     *
     * @param color Background color to clear with
     */
    virtual void clear(const Color& color = Color::Black()) = 0;

    /**
     * @brief Present the rendered frame to screen
     *
     * Swaps buffers or updates the display with rendered content.
     */
    virtual void present() = 0;

    /**
     * @brief Draw a filled rectangle
     *
     * @param rect Rectangle dimensions and position
     * @param color Fill color
     */
    virtual void drawRect(const Rect& rect, const Color& color) = 0;

    /**
     * @brief Draw a rectangle outline
     *
     * @param rect Rectangle dimensions and position
     * @param color Line color
     * @param thickness Line thickness in pixels
     */
    virtual void drawRectOutline(const Rect& rect, const Color& color, int thickness = 1) = 0;

    /**
     * @brief Draw a line between two points
     *
     * @param start Starting point
     * @param end Ending point
     * @param color Line color
     * @param thickness Line thickness in pixels
     */
    virtual void drawLine(const Point& start, const Point& end, const Color& color, int thickness = 1) = 0;

    /**
     * @brief Draw a single pixel
     *
     * @param point Pixel position
     * @param color Pixel color
     */
    virtual void drawPixel(const Point& point, const Color& color) = 0;

    /**
     * @brief Draw a surface/sprite at specified position
     *
     * @param surface Source surface to draw
     * @param destPos Destination position
     * @param sourceRect Optional source rectangle for partial drawing
     */
    virtual void drawSurface(Surface* surface, const Point& destPos, const Rect* sourceRect = nullptr) = 0;

    /**
     * @brief Draw a surface with scaling
     *
     * @param surface Source surface to draw
     * @param destRect Destination rectangle (will be scaled to fit)
     * @param sourceRect Optional source rectangle for partial drawing
     */
    virtual void drawSurfaceScaled(Surface* surface, const Rect& destRect, const Rect* sourceRect = nullptr) = 0;

    /**
     * @brief Set the current drawing color
     *
     * Some renderers maintain a current color state for operations.
     *
     * @param color New drawing color
     */
    virtual void setDrawColor(const Color& color) = 0;

    /**
     * @brief Set viewport for rendering
     *
     * Restricts rendering to a specific area of the window.
     *
     * @param viewport Viewport rectangle, or nullptr for full window
     */
    virtual void setViewport(const Rect* viewport) = 0;

    /**
     * @brief Get current viewport
     *
     * @return Current viewport rectangle
     */
    virtual Rect getViewport() const = 0;

    /**
     * @brief Set logical rendering size
     *
     * Allows rendering at a fixed resolution regardless of window size.
     *
     * @param width Logical width
     * @param height Logical height
     */
    virtual void setLogicalSize(int width, int height) = 0;

    /**
     * @brief Get renderer output size
     *
     * @param width Output width
     * @param height Output height
     */
    virtual void getOutputSize(int& width, int& height) const = 0;

    /**
     * @brief Enable or disable VSync
     *
     * @param enabled true to enable VSync, false to disable
     */
    virtual void setVSync(bool enabled) = 0;

    /**
     * @brief Check if renderer supports a feature
     *
     * @param feature Feature name (e.g., "texture_filtering", "vsync")
     * @return true if feature is supported
     */
    virtual bool supportsFeature(const char* feature) const = 0;

    /**
     * @brief Set blend mode for rendering operations
     *
     * @param mode Blend mode to use
     */
    virtual void setBlendMode(BlendMode mode) = 0;

    /**
     * @brief Set window fullscreen state
     *
     * @param fullscreen true for fullscreen, false for windowed
     */
    virtual void setFullscreen(bool fullscreen) = 0;

    /**
     * @brief Check if window is fullscreen
     *
     * @return true if fullscreen, false otherwise
     */
    virtual bool isFullscreen() const = 0;
};

} // namespace framework

#endif // FRAMEWORK_RENDERING_IRENDERER_H