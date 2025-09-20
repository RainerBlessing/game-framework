#ifndef FRAMEWORK_UI_RENDERPANEL_H
#define FRAMEWORK_UI_RENDERPANEL_H

#include <wx/wx.h>
#include <wx/timer.h>
#include <SDL.h>
#include <memory>
#include <functional>

namespace framework {

// Forward declarations
class IRenderer;

/**
 * @brief Callback function types for render panel events
 */
using PaintCallback = std::function<void(wxPaintEvent&)>;
using TimerCallback = std::function<void(wxTimerEvent&)>;
using KeyDownCallback = std::function<void(wxKeyEvent&)>;
using KeyUpCallback = std::function<void(wxKeyEvent&)>;
using ResizeCallback = std::function<void(wxSizeEvent&)>;

/**
 * @brief Generic SDL rendering panel for wxWidgets applications
 *
 * Provides a reusable SDL rendering surface integrated with wxWidgets.
 * Handles common events like painting, timing, keyboard input, and resizing.
 * Can be customized through callback functions or by subclassing.
 */
class RenderPanel : public wxPanel {
    DECLARE_CLASS(RenderPanel)
    DECLARE_EVENT_TABLE()

public:
    /**
     * @brief Constructor
     *
     * @param parent Parent window
     * @param id Window ID
     * @param pos Panel position
     * @param size Panel size
     * @param style Panel style flags
     */
    RenderPanel(wxWindow* parent,
                wxWindowID id = wxID_ANY,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                long style = wxTAB_TRAVERSAL);

    /**
     * @brief Destructor
     */
    virtual ~RenderPanel();

    /**
     * @brief Initialize SDL surface
     * @param width Surface width
     * @param height Surface height
     * @param bitsPerPixel Color depth (default: 24)
     * @return true if successful
     */
    bool initializeSurface(int width, int height, int bitsPerPixel = 24);

    /**
     * @brief Get SDL surface for rendering
     * @return Pointer to SDL surface or nullptr if not initialized
     */
    SDL_Surface* getSurface() const { return surface_; }

    /**
     * @brief Set surface data from external source
     * @param surface SDL surface (panel takes ownership)
     */
    void setSurface(SDL_Surface* surface);

    /**
     * @brief Start/stop timer for regular updates
     * @param interval Timer interval in milliseconds (0 to stop)
     */
    void setTimerInterval(int interval);

    /**
     * @brief Get current timer interval
     * @return Timer interval in milliseconds
     */
    int getTimerInterval() const;

    /**
     * @brief Check if timer is running
     * @return true if timer is active
     */
    bool isTimerRunning() const;

    /**
     * @brief Force panel refresh
     * @param eraseBackground Whether to erase background
     */
    void refreshPanel(bool eraseBackground = false);

    /**
     * @brief Set minimum panel size
     * @param size Minimum size
     */
    void setMinimumSize(const wxSize& size);

    /**
     * @brief Set maximum panel size
     * @param size Maximum size
     */
    void setMaximumSize(const wxSize& size);

    /**
     * @brief Enable/disable keyboard focus
     * @param canFocus true to allow focus
     */
    void setCanFocus(bool canFocus);

    // Callback setters for customization
    /**
     * @brief Set custom paint callback
     * @param callback Function to call on paint events
     */
    void setPaintCallback(PaintCallback callback) { paintCallback_ = callback; }

    /**
     * @brief Set custom timer callback
     * @param callback Function to call on timer events
     */
    void setTimerCallback(TimerCallback callback) { timerCallback_ = callback; }

    /**
     * @brief Set custom key down callback
     * @param callback Function to call on key down events
     */
    void setKeyDownCallback(KeyDownCallback callback) { keyDownCallback_ = callback; }

    /**
     * @brief Set custom key up callback
     * @param callback Function to call on key up events
     */
    void setKeyUpCallback(KeyUpCallback callback) { keyUpCallback_ = callback; }

    /**
     * @brief Set custom resize callback
     * @param callback Function to call on resize events
     */
    void setResizeCallback(ResizeCallback callback) { resizeCallback_ = callback; }

protected:
    // Virtual methods for subclass customization
    /**
     * @brief Called when panel needs repainting
     * @param event Paint event
     */
    virtual void onPaint(wxPaintEvent& event);

    /**
     * @brief Called on background erase
     * @param event Erase event
     */
    virtual void onEraseBackground(wxEraseEvent& event);

    /**
     * @brief Called on timer tick
     * @param event Timer event
     */
    virtual void onTimer(wxTimerEvent& event);

    /**
     * @brief Called on key press
     * @param event Key event
     */
    virtual void onKeyDown(wxKeyEvent& event);

    /**
     * @brief Called on key release
     * @param event Key event
     */
    virtual void onKeyUp(wxKeyEvent& event);

    /**
     * @brief Called on panel resize
     * @param event Size event
     */
    virtual void onSize(wxSizeEvent& event);

    /**
     * @brief Create bitmap from surface data
     * @return wxBitmap created from current surface
     */
    wxBitmap createBitmapFromSurface() const;

    /**
     * @brief Lock surface for pixel access
     * @return true if successful
     */
    bool lockSurface();

    /**
     * @brief Unlock surface after pixel access
     */
    void unlockSurface();

    /**
     * @brief Check if surface is locked
     * @return true if surface is currently locked
     */
    bool isSurfaceLocked() const { return surfaceLocked_; }

private:
    // Event handlers (internal)
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void OnKeyUp(wxKeyEvent& event);
    void OnSize(wxSizeEvent& event);

    // Helper methods
    void setupPanel();
    void cleanupSurface();

    // Member variables
    SDL_Surface* surface_;
    bool surfaceLocked_;
    bool ownsSurface_;

    std::unique_ptr<wxTimer> timer_;
    int timerInterval_;

    // Callback functions
    PaintCallback paintCallback_;
    TimerCallback timerCallback_;
    KeyDownCallback keyDownCallback_;
    KeyUpCallback keyUpCallback_;
    ResizeCallback resizeCallback_;

    // Panel configuration
    bool canFocus_;

    // Timer ID
    static const int TIMER_ID = 2000;
};

} // namespace framework

#endif // FRAMEWORK_UI_RENDERPANEL_H