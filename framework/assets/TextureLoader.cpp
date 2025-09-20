#include "TextureLoader.h"
#include <iostream>
#include <algorithm>
#include <cstring>
#include <sys/stat.h>

// Note: SDL_image is optional - if not available, only BMP support
#ifdef HAVE_SDL_IMAGE
#include <SDL2/SDL_image.h>
#endif

namespace framework {

// Texture implementation
Texture::Texture(SDL_Surface* surface)
    : surface_(surface), texture_(nullptr), renderer_(nullptr), size_(0) {
    if (surface_) {
        width_ = surface_->w;
        height_ = surface_->h;
        format_ = surface_->format->format;
        calculateSize();
    } else {
        width_ = height_ = 0;
        format_ = 0;
    }
}

Texture::Texture(SDL_Texture* texture, SDL_Renderer* renderer)
    : surface_(nullptr), texture_(texture), renderer_(renderer), size_(0) {
    if (texture_) {
        SDL_QueryTexture(texture_, &format_, nullptr, &width_, &height_);
        calculateSize();
    } else {
        width_ = height_ = 0;
        format_ = 0;
    }
}

Texture::~Texture() {
    if (surface_) {
        SDL_FreeSurface(surface_);
    }
    if (texture_) {
        SDL_DestroyTexture(texture_);
    }
}

size_t Texture::getSize() const {
    return size_;
}

bool Texture::isLoaded() const {
    return surface_ != nullptr || texture_ != nullptr;
}

std::string Texture::getType() const {
    return "texture";
}

bool Texture::hasAlpha() const {
    if (!isLoaded()) return false;

    if (surface_) {
        return SDL_ISPIXELFORMAT_ALPHA(surface_->format->format);
    }

    if (texture_) {
        return SDL_ISPIXELFORMAT_ALPHA(format_);
    }

    return false;
}

void Texture::calculateSize() {
    if (width_ > 0 && height_ > 0) {
        // Estimate size based on pixel format
        int bytesPerPixel = 4; // Default to 32-bit

        if (format_ != 0) {
            bytesPerPixel = SDL_BYTESPERPIXEL(format_);
        } else if (surface_) {
            bytesPerPixel = surface_->format->BytesPerPixel;
        }

        size_ = width_ * height_ * bytesPerPixel;
    }
}

// TextureLoader implementation
TextureLoader::TextureLoader() {
}

TextureLoader::~TextureLoader() {
}

std::shared_ptr<Texture> TextureLoader::load(const std::string& filename, const AssetLoadConfig& config) {
    TextureLoadConfig textureConfig;
    textureConfig.async = config.async;
    textureConfig.cached = config.cached;
    textureConfig.priority = config.priority;
    textureConfig.basePath = config.basePath;

    return loadTexture(filename, textureConfig);
}

bool TextureLoader::supports(const std::string& filename) const {
    std::string ext = getExtension(filename);

    // Always support BMP
    if (ext == "bmp") {
        return true;
    }

#ifdef HAVE_SDL_IMAGE
    // Support common formats if SDL_image is available
    return (ext == "png" || ext == "jpg" || ext == "jpeg" ||
            ext == "gif" || ext == "tif" || ext == "tiff" ||
            ext == "tga" || ext == "pcx" || ext == "pnm" ||
            ext == "xpm" || ext == "xcf" || ext == "lbm" ||
            ext == "iff");
#else
    return false;
#endif
}

std::string TextureLoader::getType() const {
    return "texture";
}

std::shared_ptr<Texture> TextureLoader::loadTexture(const std::string& filename, const TextureLoadConfig& config) {
    // Check if file exists
    struct stat buffer;
    if (stat(filename.c_str(), &buffer) != 0) {
        std::cerr << "TextureLoader: File not found: " << filename << std::endl;
        return nullptr;
    }

    SDL_Surface* surface = nullptr;

    // Try to load the image
    std::string ext = getExtension(filename);
    if (ext == "bmp") {
        surface = loadBMP(filename);
    } else {
        surface = loadImage(filename);
    }

    if (!surface) {
        std::cerr << "TextureLoader: Failed to load image: " << filename << std::endl;
        return nullptr;
    }

    // Optimize surface if needed
    if (config.pixelFormat != 0) {
        SDL_Surface* optimized = optimizeSurface(surface, config.pixelFormat);
        if (optimized) {
            SDL_FreeSurface(surface);
            surface = optimized;
        }
    }

    // Convert to texture if requested
    if (config.convertToTexture && config.renderer) {
        SDL_Texture* texture = createTexture(surface, config.renderer);
        if (texture) {
            SDL_FreeSurface(surface);
            return std::shared_ptr<Texture>(new Texture(texture, config.renderer));
        }
    }

    return std::shared_ptr<Texture>(new Texture(surface));
}

std::shared_ptr<Texture> TextureLoader::createFromPixels(const void* pixels, int width, int height,
                                                        Uint32 format, int pitch) {
    if (!pixels || width <= 0 || height <= 0) {
        return nullptr;
    }

    if (pitch == 0) {
        pitch = width * SDL_BYTESPERPIXEL(format);
    }

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormatFrom(
        const_cast<void*>(pixels), width, height, SDL_BITSPERPIXEL(format), pitch, format);

    if (!surface) {
        std::cerr << "TextureLoader: Failed to create surface from pixels: " << SDL_GetError() << std::endl;
        return nullptr;
    }

    return std::shared_ptr<Texture>(new Texture(surface));
}

std::shared_ptr<Texture> TextureLoader::createEmpty(int width, int height, Uint32 format) {
    if (width <= 0 || height <= 0) {
        return nullptr;
    }

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(0, width, height,
                                                         SDL_BITSPERPIXEL(format), format);

    if (!surface) {
        std::cerr << "TextureLoader: Failed to create empty surface: " << SDL_GetError() << std::endl;
        return nullptr;
    }

    return std::shared_ptr<Texture>(new Texture(surface));
}

SDL_Surface* TextureLoader::loadBMP(const std::string& filename) const {
    SDL_Surface* surface = SDL_LoadBMP(filename.c_str());
    if (!surface) {
        std::cerr << "TextureLoader: Failed to load BMP: " << SDL_GetError() << std::endl;
    }
    return surface;
}

SDL_Surface* TextureLoader::loadImage(const std::string& filename) const {
#ifdef HAVE_SDL_IMAGE
    SDL_Surface* surface = IMG_Load(filename.c_str());
    if (!surface) {
        std::cerr << "TextureLoader: Failed to load image with SDL_image: " << IMG_GetError() << std::endl;
    }
    return surface;
#else
    // Fallback to BMP only
    std::string ext = getExtension(filename);
    if (ext == "bmp") {
        return loadBMP(filename);
    }

    std::cerr << "TextureLoader: SDL_image not available, only BMP format supported" << std::endl;
    return nullptr;
#endif
}

SDL_Surface* TextureLoader::optimizeSurface(SDL_Surface* surface, Uint32 targetFormat) const {
    if (!surface) return nullptr;

    SDL_Surface* optimized = SDL_ConvertSurfaceFormat(surface, targetFormat, 0);
    if (!optimized) {
        std::cerr << "TextureLoader: Failed to optimize surface: " << SDL_GetError() << std::endl;
    }

    return optimized;
}

SDL_Texture* TextureLoader::createTexture(SDL_Surface* surface, SDL_Renderer* renderer) const {
    if (!surface || !renderer) return nullptr;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        std::cerr << "TextureLoader: Failed to create texture: " << SDL_GetError() << std::endl;
    }

    return texture;
}

std::string TextureLoader::getExtension(const std::string& filename) const {
    size_t dotPos = filename.find_last_of('.');
    if (dotPos == std::string::npos || dotPos == filename.length() - 1) {
        return "";
    }

    std::string ext = filename.substr(dotPos + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext;
}

bool TextureLoader::formatHasAlpha(Uint32 format) const {
    return SDL_ISPIXELFORMAT_ALPHA(format);
}

} // namespace framework