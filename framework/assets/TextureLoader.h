#ifndef FRAMEWORK_ASSETS_TEXTURELOADER_H
#define FRAMEWORK_ASSETS_TEXTURELOADER_H

#include "AssetManager.h"
#include "../rendering/Surface.h"
#include <SDL2/SDL.h>
#include <string>
#include <memory>

namespace framework {

/**
 * @brief Texture asset containing SDL surface or texture
 */
class Texture : public Asset {
public:
    /**
     * @brief Constructor for SDL_Surface
     * @param surface SDL surface (takes ownership)
     */
    explicit Texture(SDL_Surface* surface);

    /**
     * @brief Constructor for SDL_Texture
     * @param texture SDL texture (takes ownership)
     * @param renderer Renderer that created the texture
     */
    Texture(SDL_Texture* texture, SDL_Renderer* renderer);

    /**
     * @brief Destructor
     */
    virtual ~Texture();

    // Asset interface
    size_t getSize() const override;
    bool isLoaded() const override;
    std::string getType() const override;

    /**
     * @brief Get SDL surface
     * @return Surface pointer or nullptr
     */
    SDL_Surface* getSurface() const { return surface_; }

    /**
     * @brief Get SDL texture
     * @return Texture pointer or nullptr
     */
    SDL_Texture* getTexture() const { return texture_; }

    /**
     * @brief Get texture width
     * @return Width in pixels
     */
    int getWidth() const { return width_; }

    /**
     * @brief Get texture height
     * @return Height in pixels
     */
    int getHeight() const { return height_; }

    /**
     * @brief Get pixel format
     * @return SDL pixel format
     */
    Uint32 getFormat() const { return format_; }

    /**
     * @brief Check if texture has alpha channel
     * @return true if has alpha
     */
    bool hasAlpha() const;

private:
    SDL_Surface* surface_;
    SDL_Texture* texture_;
    SDL_Renderer* renderer_;
    int width_;
    int height_;
    Uint32 format_;
    size_t size_;

    void calculateSize();
};

/**
 * @brief Configuration for texture loading
 */
struct TextureLoadConfig : public AssetLoadConfig {
    bool generateMipmaps;      // Generate mipmaps (if supported)
    bool convertToTexture;     // Convert surface to hardware texture
    SDL_Renderer* renderer;    // Renderer for texture creation
    Uint32 pixelFormat;        // Target pixel format (0 = auto)

    TextureLoadConfig()
        : AssetLoadConfig(), generateMipmaps(false), convertToTexture(false),
          renderer(nullptr), pixelFormat(0) {}
};

/**
 * @brief Loader for image files to SDL surfaces and textures
 *
 * Supports loading common image formats and converting them to
 * SDL_Surface or SDL_Texture objects. Handles pixel format conversion
 * and provides options for optimization.
 */
class TextureLoader : public AssetLoader<Texture> {
public:
    /**
     * @brief Constructor
     */
    TextureLoader();

    /**
     * @brief Destructor
     */
    virtual ~TextureLoader();

    // AssetLoader interface
    std::shared_ptr<Texture> load(const std::string& filename, const AssetLoadConfig& config) override;
    bool supports(const std::string& filename) const override;
    std::string getType() const override;

    /**
     * @brief Load texture with specific configuration
     * @param filename Image filename
     * @param config Texture-specific configuration
     * @return Loaded texture or nullptr
     */
    std::shared_ptr<Texture> loadTexture(const std::string& filename, const TextureLoadConfig& config);

    /**
     * @brief Create texture from raw pixel data
     * @param pixels Raw pixel data
     * @param width Image width
     * @param height Image height
     * @param format Pixel format
     * @param pitch Bytes per row
     * @return Created texture or nullptr
     */
    std::shared_ptr<Texture> createFromPixels(const void* pixels, int width, int height,
                                             Uint32 format, int pitch = 0);

    /**
     * @brief Create empty texture
     * @param width Texture width
     * @param height Texture height
     * @param format Pixel format
     * @return Created texture or nullptr
     */
    std::shared_ptr<Texture> createEmpty(int width, int height, Uint32 format);

private:
    /**
     * @brief Load BMP file (always available)
     * @param filename BMP filename
     * @return SDL surface or nullptr
     */
    SDL_Surface* loadBMP(const std::string& filename) const;

    /**
     * @brief Load image using SDL_image (if available)
     * @param filename Image filename
     * @return SDL surface or nullptr
     */
    SDL_Surface* loadImage(const std::string& filename) const;

    /**
     * @brief Convert surface to optimal format
     * @param surface Source surface
     * @param targetFormat Target pixel format (0 = auto)
     * @return Optimized surface or nullptr
     */
    SDL_Surface* optimizeSurface(SDL_Surface* surface, Uint32 targetFormat) const;

    /**
     * @brief Convert surface to texture
     * @param surface Source surface
     * @param renderer Target renderer
     * @return SDL texture or nullptr
     */
    SDL_Texture* createTexture(SDL_Surface* surface, SDL_Renderer* renderer) const;

    /**
     * @brief Get file extension in lowercase
     * @param filename Full filename
     * @return Extension string
     */
    std::string getExtension(const std::string& filename) const;

    /**
     * @brief Check if format supports alpha
     * @param format SDL pixel format
     * @return true if supports alpha
     */
    bool formatHasAlpha(Uint32 format) const;
};

} // namespace framework

#endif // FRAMEWORK_ASSETS_TEXTURELOADER_H