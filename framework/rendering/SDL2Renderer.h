#ifndef FRAMEWORK_RENDERING_SDL2RENDERER_H
#define FRAMEWORK_RENDERING_SDL2RENDERER_H

#include "IRenderer.h"
#include <SDL.h>
#include <memory>

namespace framework {

// Forward declaration
class Surface;

/**
 * @brief SDL2-based implementation of the IRenderer interface
 *
 * Provides hardware-accelerated 2D rendering using SDL2. Manages SDL_Renderer,
 * SDL_Window, and various rendering states.
 */
class SDL2Renderer : public IRenderer {
public:
    /**
     * @brief Construct SDL2Renderer with existing window and renderer
     *
     * @param window SDL window (not owned by this class)
     * @param renderer SDL renderer (not owned by this class)
     */
    SDL2Renderer(SDL_Window* window, SDL_Renderer* renderer);

    /**
     * @brief Construct SDL2Renderer and create window and renderer
     *
     * @param title Window title
     * @param width Window width
     * @param height Window height
     * @param flags SDL window flags
     */
    SDL2Renderer(const char* title, int width, int height, Uint32 flags = 0);

    /**
     * @brief Destructor
     */
    virtual ~SDL2Renderer();

    // Disable copy constructor and assignment
    SDL2Renderer(const SDL2Renderer&) = delete;
    SDL2Renderer& operator=(const SDL2Renderer&) = delete;

    // IRenderer interface implementation
    void clear(const Color& color = Color::Black()) override;
    void present() override;
    void drawRect(const Rect& rect, const Color& color) override;
    void drawRectOutline(const Rect& rect, const Color& color, int thickness = 1) override;
    void drawLine(const Point& start, const Point& end, const Color& color, int thickness = 1) override;
    void drawPixel(const Point& point, const Color& color) override;
    void drawSurface(Surface* surface, const Point& destPos, const Rect* sourceRect = nullptr) override;
    void drawSurfaceScaled(Surface* surface, const Rect& destRect, const Rect* sourceRect = nullptr) override;
    void setDrawColor(const Color& color) override;
    void setViewport(const Rect* viewport) override;
    Rect getViewport() const override;
    void setLogicalSize(int width, int height) override;
    void getOutputSize(int& width, int& height) const override;
    void setVSync(bool enabled) override;
    bool supportsFeature(const char* feature) const override;
    void setBlendMode(BlendMode mode) override;

    /**
     * @brief Get the SDL window handle
     * @return SDL_Window pointer
     */
    SDL_Window* getWindow() const { return window_; }

    /**
     * @brief Get the SDL renderer handle
     * @return SDL_Renderer pointer
     */
    SDL_Renderer* getRenderer() const { return renderer_; }

    /**
     * @brief Create SDL texture from surface
     * @param surface SDL surface to convert
     * @return SDL_Texture pointer (caller owns)
     */
    SDL_Texture* createTextureFromSurface(SDL_Surface* surface);

    /**
     * @brief Set window fullscreen state
     * @param fullscreen true for fullscreen, false for windowed
     */
    void setFullscreen(bool fullscreen);

    /**
     * @brief Check if window is fullscreen
     * @return true if fullscreen, false otherwise
     */
    bool isFullscreen() const;

private:
    /**
     * @brief Initialize SDL subsystems
     */
    void initializeSDL();

    /**
     * @brief Convert framework Color to SDL color components
     */
    void setSDLColor(const Color& color);

    /**
     * @brief Convert framework Rect to SDL_Rect
     */
    SDL_Rect toSDLRect(const Rect& rect) const;

    /**
     * @brief Convert framework Point to SDL coordinates
     */
    void toSDLPoint(const Point& point, int& x, int& y) const;

    SDL_Window* window_;           // SDL window handle
    SDL_Renderer* renderer_;       // SDL renderer handle
    bool ownsWindow_;             // True if we created the window
    bool ownsRenderer_;           // True if we created the renderer
    Color currentDrawColor_;      // Current drawing color
    Rect currentViewport_;        // Current viewport
    bool vsyncEnabled_;           // VSync state
};

} // namespace framework

#endif // FRAMEWORK_RENDERING_SDL2RENDERER_H