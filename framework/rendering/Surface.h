#ifndef FRAMEWORK_RENDERING_SURFACE_H
#define FRAMEWORK_RENDERING_SURFACE_H

#include <SDL.h>
#include <memory>

namespace framework {

/**
 * @brief RAII wrapper for SDL_Surface
 *
 * Provides automatic memory management for SDL surfaces with
 * safe operations and exception safety.
 */
class Surface {
public:
    /**
     * @brief Create surface from existing SDL_Surface
     * @param surface SDL surface (ownership transferred)
     */
    explicit Surface(SDL_Surface* surface);

    /**
     * @brief Create surface with specified dimensions and format
     * @param width Surface width
     * @param height Surface height
     * @param bitsPerPixel Bits per pixel (8, 16, 24, or 32)
     */
    Surface(int width, int height, int bitsPerPixel = 32);

    /**
     * @brief Destructor - automatically frees SDL surface
     */
    ~Surface();

    // Disable copy constructor and assignment (surfaces should be moved)
    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;

    // Enable move constructor and assignment
    Surface(Surface&& other) noexcept;
    Surface& operator=(Surface&& other) noexcept;

    /**
     * @brief Get the underlying SDL_Surface
     * @return SDL_Surface pointer (still owned by this object)
     */
    SDL_Surface* get() const { return surface_; }

    /**
     * @brief Release ownership of SDL_Surface
     * @return SDL_Surface pointer (caller now owns)
     */
    SDL_Surface* release();

    /**
     * @brief Check if surface is valid
     * @return true if surface is not null
     */
    bool isValid() const { return surface_ != nullptr; }

    /**
     * @brief Get surface width
     * @return Width in pixels
     */
    int getWidth() const;

    /**
     * @brief Get surface height
     * @return Height in pixels
     */
    int getHeight() const;

    /**
     * @brief Get surface format information
     * @return SDL_PixelFormat pointer
     */
    const SDL_PixelFormat* getFormat() const;

    /**
     * @brief Lock surface for direct pixel access
     * @return true if successful
     */
    bool lock();

    /**
     * @brief Unlock surface after direct pixel access
     */
    void unlock();

    /**
     * @brief Fill entire surface with color
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     */
    void fill(Uint8 r, Uint8 g, Uint8 b);

    /**
     * @brief Set pixel at specified coordinates
     * @param x X coordinate
     * @param y Y coordinate
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     */
    void setPixel(int x, int y, Uint8 r, Uint8 g, Uint8 b);

    /**
     * @brief Get pixel color at specified coordinates
     * @param x X coordinate
     * @param y Y coordinate
     * @param r Output red component
     * @param g Output green component
     * @param b Output blue component
     */
    void getPixel(int x, int y, Uint8& r, Uint8& g, Uint8& b) const;

    /**
     * @brief Blit this surface onto another surface
     * @param dest Destination surface
     * @param destX Destination X coordinate
     * @param destY Destination Y coordinate
     * @param srcRect Source rectangle (nullptr for entire surface)
     */
    void blitTo(Surface& dest, int destX, int destY, const SDL_Rect* srcRect = nullptr);

    /**
     * @brief Create a copy of this surface
     * @return New Surface object with copied data
     */
    std::unique_ptr<Surface> clone() const;

    /**
     * @brief Load surface from image file
     * @param filename Path to image file
     * @return Surface object or nullptr if failed
     */
    static std::unique_ptr<Surface> loadFromFile(const char* filename);

private:
    SDL_Surface* surface_;
    bool locked_;

    /**
     * @brief Get pixel at coordinates without bounds checking
     */
    Uint32 getPixelUnsafe(int x, int y) const;

    /**
     * @brief Set pixel at coordinates without bounds checking
     */
    void setPixelUnsafe(int x, int y, Uint32 pixel);
};

} // namespace framework

#endif // FRAMEWORK_RENDERING_SURFACE_H