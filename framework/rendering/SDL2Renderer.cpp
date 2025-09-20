#include "SDL2Renderer.h"
#include "Surface.h"
#include <stdexcept>
#include <cstring>

namespace framework {

SDL2Renderer::SDL2Renderer(SDL_Window* window, SDL_Renderer* renderer)
    : window_(window), renderer_(renderer), ownsWindow_(false), ownsRenderer_(false),
      currentDrawColor_(Color::White()), vsyncEnabled_(false) {

    if (!window_ || !renderer_) {
        throw std::runtime_error("Invalid window or renderer provided to SDL2Renderer");
    }

    // Initialize viewport to full window size
    int width, height;
    SDL_GetWindowSize(window_, &width, &height);
    currentViewport_ = Rect(0, 0, width, height);
}

SDL2Renderer::SDL2Renderer(const char* title, int width, int height, Uint32 flags)
    : window_(nullptr), renderer_(nullptr), ownsWindow_(true), ownsRenderer_(true),
      currentDrawColor_(Color::White()), vsyncEnabled_(false) {

    initializeSDL();

    // Create window
    window_ = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        flags | SDL_WINDOW_SHOWN
    );

    if (!window_) {
        throw std::runtime_error(std::string("Failed to create SDL window: ") + SDL_GetError());
    }

    // Create renderer with VSync support
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        SDL_DestroyWindow(window_);
        throw std::runtime_error(std::string("Failed to create SDL renderer: ") + SDL_GetError());
    }

    // Enable alpha blending
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);

    // Set scale quality for better fullscreen scaling
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"); // Linear filtering

    // Initialize viewport
    currentViewport_ = Rect(0, 0, width, height);
    vsyncEnabled_ = true; // Created with VSync
}

SDL2Renderer::~SDL2Renderer() {
    if (ownsRenderer_ && renderer_) {
        SDL_DestroyRenderer(renderer_);
    }

    if (ownsWindow_ && window_) {
        SDL_DestroyWindow(window_);
    }
}

void SDL2Renderer::initializeSDL() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());
    }
}

void SDL2Renderer::clear(const Color& color) {
    setSDLColor(color);
    SDL_RenderClear(renderer_);
}

void SDL2Renderer::present() {
    SDL_RenderPresent(renderer_);
}

void SDL2Renderer::drawRect(const Rect& rect, const Color& color) {
    setSDLColor(color);
    SDL_Rect sdlRect = toSDLRect(rect);
    SDL_RenderFillRect(renderer_, &sdlRect);
}

void SDL2Renderer::drawRectOutline(const Rect& rect, const Color& color, int thickness) {
    setSDLColor(color);
    SDL_Rect sdlRect = toSDLRect(rect);

    if (thickness <= 1) {
        SDL_RenderDrawRect(renderer_, &sdlRect);
    } else {
        // Draw thick outline by drawing multiple rectangles
        for (int i = 0; i < thickness; ++i) {
            SDL_Rect thickRect = {
                sdlRect.x - i,
                sdlRect.y - i,
                sdlRect.w + 2 * i,
                sdlRect.h + 2 * i
            };
            SDL_RenderDrawRect(renderer_, &thickRect);
        }
    }
}

void SDL2Renderer::drawLine(const Point& start, const Point& end, const Color& color, int thickness) {
    setSDLColor(color);

    int x1, y1, x2, y2;
    toSDLPoint(start, x1, y1);
    toSDLPoint(end, x2, y2);

    if (thickness <= 1) {
        SDL_RenderDrawLine(renderer_, x1, y1, x2, y2);
    } else {
        // Draw thick line by drawing multiple parallel lines
        // This is a simple implementation - could be improved with proper line drawing
        for (int i = -thickness/2; i <= thickness/2; ++i) {
            SDL_RenderDrawLine(renderer_, x1 + i, y1, x2 + i, y2);
            SDL_RenderDrawLine(renderer_, x1, y1 + i, x2, y2 + i);
        }
    }
}

void SDL2Renderer::drawPixel(const Point& point, const Color& color) {
    setSDLColor(color);
    int x, y;
    toSDLPoint(point, x, y);
    SDL_RenderDrawPoint(renderer_, x, y);
}

void SDL2Renderer::drawSurface(Surface* surface, const Point& destPos, const Rect* sourceRect) {
    if (!surface || !surface->isValid()) return;

    // Create texture from surface
    SDL_Texture* texture = createTextureFromSurface(surface->get());
    if (!texture) return;

    // Set up destination rectangle
    SDL_Rect destRect;
    destRect.x = destPos.x;
    destRect.y = destPos.y;

    if (sourceRect) {
        destRect.w = sourceRect->width;
        destRect.h = sourceRect->height;
    } else {
        destRect.w = surface->getWidth();
        destRect.h = surface->getHeight();
    }

    // Set up source rectangle
    SDL_Rect srcRect;
    SDL_Rect* srcRectPtr = nullptr;
    if (sourceRect) {
        srcRect = toSDLRect(*sourceRect);
        srcRectPtr = &srcRect;
    }

    // Render texture
    SDL_RenderCopy(renderer_, texture, srcRectPtr, &destRect);

    // Clean up texture
    SDL_DestroyTexture(texture);
}

void SDL2Renderer::drawSurfaceScaled(Surface* surface, const Rect& destRect, const Rect* sourceRect) {
    if (!surface || !surface->isValid()) return;

    // Create texture from surface
    SDL_Texture* texture = createTextureFromSurface(surface->get());
    if (!texture) return;

    // Convert rectangles
    SDL_Rect sdlDestRect = toSDLRect(destRect);

    SDL_Rect srcRect;
    SDL_Rect* srcRectPtr = nullptr;
    if (sourceRect) {
        srcRect = toSDLRect(*sourceRect);
        srcRectPtr = &srcRect;
    }

    // Render texture with scaling
    SDL_RenderCopy(renderer_, texture, srcRectPtr, &sdlDestRect);

    // Clean up texture
    SDL_DestroyTexture(texture);
}

void SDL2Renderer::setDrawColor(const Color& color) {
    currentDrawColor_ = color;
    setSDLColor(color);
}

void SDL2Renderer::setViewport(const Rect* viewport) {
    if (viewport) {
        currentViewport_ = *viewport;
        SDL_Rect sdlRect = toSDLRect(*viewport);
        SDL_RenderSetViewport(renderer_, &sdlRect);
    } else {
        // Reset to full window
        int width, height;
        SDL_GetWindowSize(window_, &width, &height);
        currentViewport_ = Rect(0, 0, width, height);
        SDL_RenderSetViewport(renderer_, nullptr);
    }
}

Rect SDL2Renderer::getViewport() const {
    return currentViewport_;
}

void SDL2Renderer::setLogicalSize(int width, int height) {
    SDL_RenderSetLogicalSize(renderer_, width, height);
}

void SDL2Renderer::getOutputSize(int& width, int& height) const {
    SDL_GetRendererOutputSize(renderer_, &width, &height);
}

void SDL2Renderer::setVSync(bool enabled) {
    // Note: SDL2 doesn't allow changing VSync after renderer creation
    // This would require recreating the renderer
    vsyncEnabled_ = enabled;
}

bool SDL2Renderer::supportsFeature(const char* feature) const {
    if (!feature) return false;

    if (std::strcmp(feature, "vsync") == 0) {
        return vsyncEnabled_;
    } else if (std::strcmp(feature, "hardware_acceleration") == 0) {
        SDL_RendererInfo info;
        if (SDL_GetRendererInfo(renderer_, &info) == 0) {
            return (info.flags & SDL_RENDERER_ACCELERATED) != 0;
        }
    } else if (std::strcmp(feature, "texture_filtering") == 0) {
        return true; // SDL2 supports texture filtering
    } else if (std::strcmp(feature, "alpha_blending") == 0) {
        return true; // We enable alpha blending by default
    }

    return false;
}

void SDL2Renderer::setBlendMode(BlendMode mode) {
    SDL_BlendMode sdlBlendMode = SDL_BLENDMODE_NONE;

    switch (mode) {
        case BlendMode::None:
            sdlBlendMode = SDL_BLENDMODE_NONE;
            break;
        case BlendMode::Alpha:
            sdlBlendMode = SDL_BLENDMODE_BLEND;
            break;
        case BlendMode::Add:
            sdlBlendMode = SDL_BLENDMODE_ADD;
            break;
        case BlendMode::Multiply:
            sdlBlendMode = SDL_BLENDMODE_MUL;
            break;
    }

    SDL_SetRenderDrawBlendMode(renderer_, sdlBlendMode);
}

SDL_Texture* SDL2Renderer::createTextureFromSurface(SDL_Surface* surface) {
    if (!surface) return nullptr;
    return SDL_CreateTextureFromSurface(renderer_, surface);
}

void SDL2Renderer::setFullscreen(bool fullscreen) {
    if (fullscreen) {
        SDL_SetWindowFullscreen(window_, SDL_WINDOW_FULLSCREEN_DESKTOP);
    } else {
        SDL_SetWindowFullscreen(window_, 0);
    }
}

bool SDL2Renderer::isFullscreen() const {
    Uint32 flags = SDL_GetWindowFlags(window_);
    return (flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP)) != 0;
}

void SDL2Renderer::setSDLColor(const Color& color) {
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
}

SDL_Rect SDL2Renderer::toSDLRect(const Rect& rect) const {
    SDL_Rect sdlRect;
    sdlRect.x = rect.x;
    sdlRect.y = rect.y;
    sdlRect.w = rect.width;
    sdlRect.h = rect.height;
    return sdlRect;
}

void SDL2Renderer::toSDLPoint(const Point& point, int& x, int& y) const {
    x = point.x;
    y = point.y;
}

} // namespace framework