#include "Surface.h"
#include <stdexcept>

// SDL_image is optional for now - can be added later when needed
// #include <SDL_image.h>

namespace framework {

Surface::Surface(SDL_Surface* surface) : surface_(surface), locked_(false) {
    if (!surface_) {
        throw std::invalid_argument("Cannot create Surface with null SDL_Surface");
    }
}

Surface::Surface(int width, int height, int bitsPerPixel) : surface_(nullptr), locked_(false) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Surface dimensions must be positive");
    }

    if (bitsPerPixel != 8 && bitsPerPixel != 16 && bitsPerPixel != 24 && bitsPerPixel != 32) {
        throw std::invalid_argument("bitsPerPixel must be 8, 16, 24, or 32");
    }

    // Create RGB surface with appropriate masks
    Uint32 rmask, gmask, bmask, amask;

#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    rmask = 0xff000000;
    gmask = 0x00ff0000;
    bmask = 0x0000ff00;
    amask = 0x000000ff;
#else
    rmask = 0x000000ff;
    gmask = 0x0000ff00;
    bmask = 0x00ff0000;
    amask = 0xff000000;
#endif

    if (bitsPerPixel < 32) {
        amask = 0; // No alpha for lower bit depths
    }

    surface_ = SDL_CreateRGBSurface(0, width, height, bitsPerPixel, rmask, gmask, bmask, amask);
    if (!surface_) {
        throw std::runtime_error(std::string("Failed to create SDL surface: ") + SDL_GetError());
    }
}

Surface::~Surface() {
    if (surface_) {
        if (locked_) {
            SDL_UnlockSurface(surface_);
        }
        SDL_FreeSurface(surface_);
    }
}

Surface::Surface(Surface&& other) noexcept
    : surface_(other.surface_), locked_(other.locked_) {
    other.surface_ = nullptr;
    other.locked_ = false;
}

Surface& Surface::operator=(Surface&& other) noexcept {
    if (this != &other) {
        // Clean up current surface
        if (surface_) {
            if (locked_) {
                SDL_UnlockSurface(surface_);
            }
            SDL_FreeSurface(surface_);
        }

        // Move from other
        surface_ = other.surface_;
        locked_ = other.locked_;
        other.surface_ = nullptr;
        other.locked_ = false;
    }
    return *this;
}

SDL_Surface* Surface::release() {
    SDL_Surface* released = surface_;
    surface_ = nullptr;
    locked_ = false;
    return released;
}

int Surface::getWidth() const {
    return surface_ ? surface_->w : 0;
}

int Surface::getHeight() const {
    return surface_ ? surface_->h : 0;
}

const SDL_PixelFormat* Surface::getFormat() const {
    return surface_ ? surface_->format : nullptr;
}

bool Surface::lock() {
    if (!surface_ || locked_) {
        return false;
    }

    if (SDL_MUSTLOCK(surface_)) {
        if (SDL_LockSurface(surface_) < 0) {
            return false;
        }
    }

    locked_ = true;
    return true;
}

void Surface::unlock() {
    if (surface_ && locked_) {
        if (SDL_MUSTLOCK(surface_)) {
            SDL_UnlockSurface(surface_);
        }
        locked_ = false;
    }
}

void Surface::fill(Uint8 r, Uint8 g, Uint8 b) {
    if (!surface_) return;

    Uint32 color = SDL_MapRGB(surface_->format, r, g, b);
    SDL_FillRect(surface_, nullptr, color);
}

void Surface::setPixel(int x, int y, Uint8 r, Uint8 g, Uint8 b) {
    if (!surface_ || x < 0 || y < 0 || x >= surface_->w || y >= surface_->h) {
        return;
    }

    Uint32 pixel = SDL_MapRGB(surface_->format, r, g, b);

    bool needsLock = SDL_MUSTLOCK(surface_) && !locked_;
    if (needsLock) {
        SDL_LockSurface(surface_);
    }

    setPixelUnsafe(x, y, pixel);

    if (needsLock) {
        SDL_UnlockSurface(surface_);
    }
}

void Surface::getPixel(int x, int y, Uint8& r, Uint8& g, Uint8& b) const {
    if (!surface_ || x < 0 || y < 0 || x >= surface_->w || y >= surface_->h) {
        r = g = b = 0;
        return;
    }

    bool needsLock = SDL_MUSTLOCK(surface_) && !locked_;
    if (needsLock) {
        SDL_LockSurface(surface_);
    }

    Uint32 pixel = getPixelUnsafe(x, y);
    SDL_GetRGB(pixel, surface_->format, &r, &g, &b);

    if (needsLock) {
        SDL_UnlockSurface(surface_);
    }
}

void Surface::blitTo(Surface& dest, int destX, int destY, const SDL_Rect* srcRect) {
    if (!surface_ || !dest.surface_) return;

    SDL_Rect destRect = { destX, destY, 0, 0 };
    SDL_BlitSurface(surface_, srcRect, dest.surface_, &destRect);
}

std::unique_ptr<Surface> Surface::clone() const {
    if (!surface_) return nullptr;

    SDL_Surface* cloned = SDL_ConvertSurface(surface_, surface_->format, surface_->flags);
    if (!cloned) return nullptr;

    return std::unique_ptr<Surface>(new Surface(cloned));
}

std::unique_ptr<Surface> Surface::loadFromFile(const char* filename) {
    if (!filename) return nullptr;

    SDL_Surface* loaded = nullptr;

    // TODO: Try SDL_image first (supports more formats) when SDL_image is available
    // loaded = IMG_Load(filename);

    // Use SDL_LoadBMP for now (basic format support)
    loaded = SDL_LoadBMP(filename);

    if (!loaded) {
        return nullptr;
    }

    return std::unique_ptr<Surface>(new Surface(loaded));
}

Uint32 Surface::getPixelUnsafe(int x, int y) const {
    int bpp = surface_->format->BytesPerPixel;
    Uint8* p = (Uint8*)surface_->pixels + y * surface_->pitch + x * bpp;

    switch (bpp) {
        case 1:
            return *p;
        case 2:
            return *(Uint16*)p;
        case 3:
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
            return p[0] << 16 | p[1] << 8 | p[2];
#else
            return p[0] | p[1] << 8 | p[2] << 16;
#endif
        case 4:
            return *(Uint32*)p;
        default:
            return 0;
    }
}

void Surface::setPixelUnsafe(int x, int y, Uint32 pixel) {
    int bpp = surface_->format->BytesPerPixel;
    Uint8* p = (Uint8*)surface_->pixels + y * surface_->pitch + x * bpp;

    switch (bpp) {
        case 1:
            *p = pixel;
            break;
        case 2:
            *(Uint16*)p = pixel;
            break;
        case 3:
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
            p[0] = (pixel >> 16) & 0xff;
            p[1] = (pixel >> 8) & 0xff;
            p[2] = pixel & 0xff;
#else
            p[0] = pixel & 0xff;
            p[1] = (pixel >> 8) & 0xff;
            p[2] = (pixel >> 16) & 0xff;
#endif
            break;
        case 4:
            *(Uint32*)p = pixel;
            break;
    }
}

} // namespace framework