#include "RenderPanel.h"
#include <wx/dcbuffer.h>
#include <wx/image.h>

namespace framework {

IMPLEMENT_CLASS(RenderPanel, wxPanel)

const int RenderPanel::TIMER_ID;

BEGIN_EVENT_TABLE(RenderPanel, wxPanel)
    EVT_PAINT(RenderPanel::OnPaint)
    EVT_ERASE_BACKGROUND(RenderPanel::OnEraseBackground)
    EVT_TIMER(RenderPanel::TIMER_ID, RenderPanel::OnTimer)
    EVT_KEY_DOWN(RenderPanel::OnKeyDown)
    EVT_KEY_UP(RenderPanel::OnKeyUp)
    EVT_SIZE(RenderPanel::OnSize)
END_EVENT_TABLE()

RenderPanel::RenderPanel(wxWindow* parent,
                         wxWindowID id,
                         const wxPoint& pos,
                         const wxSize& size,
                         long style)
    : wxPanel(parent, id, pos, size, style),
      surface_(nullptr), surfaceLocked_(false), ownsSurface_(false),
      timer_(nullptr), timerInterval_(0),
      canFocus_(true) {

    setupPanel();
}

RenderPanel::~RenderPanel() {
    if (timer_ && timer_->IsRunning()) {
        timer_->Stop();
    }
    cleanupSurface();
}

bool RenderPanel::initializeSurface(int width, int height, int bitsPerPixel) {
    cleanupSurface();

    // Create SDL surface
    surface_ = SDL_CreateRGBSurface(0, width, height, bitsPerPixel,
                                   0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000);

    if (!surface_) {
        return false;
    }

    ownsSurface_ = true;
    surfaceLocked_ = false;

    // Fill with black initially
    SDL_FillRect(surface_, nullptr, SDL_MapRGB(surface_->format, 0, 0, 0));

    return true;
}

void RenderPanel::setSurface(SDL_Surface* surface) {
    cleanupSurface();
    surface_ = surface;
    ownsSurface_ = false;
    surfaceLocked_ = false;
}

void RenderPanel::setTimerInterval(int interval) {
    if (interval <= 0) {
        // Stop timer
        if (timer_ && timer_->IsRunning()) {
            timer_->Stop();
        }
        timerInterval_ = 0;
        return;
    }

    timerInterval_ = interval;

    if (!timer_) {
        timer_ = std::unique_ptr<wxTimer>(new wxTimer(this, TIMER_ID));
    }

    if (timer_->IsRunning()) {
        timer_->Stop();
    }

    timer_->Start(interval);
}

int RenderPanel::getTimerInterval() const {
    return timerInterval_;
}

bool RenderPanel::isTimerRunning() const {
    return timer_ && timer_->IsRunning();
}

void RenderPanel::refreshPanel(bool eraseBackground) {
    Refresh(eraseBackground);
}

void RenderPanel::setMinimumSize(const wxSize& size) {
    SetMinSize(size);
}

void RenderPanel::setMaximumSize(const wxSize& size) {
    SetMaxSize(size);
}

void RenderPanel::setCanFocus(bool canFocus) {
    canFocus_ = canFocus;
    if (canFocus_) {
        SetCanFocus(true);
    }
}

void RenderPanel::onPaint(wxPaintEvent& event) {
    if (paintCallback_) {
        paintCallback_(event);
        return;
    }

    // Default paint implementation
    if (!surface_) {
        return;
    }

    wxBitmap bitmap = createBitmapFromSurface();
    if (!bitmap.IsOk()) {
        return;
    }

    wxBufferedPaintDC dc(this, bitmap);
    // Additional drawing can be done here by subclasses
}

void RenderPanel::onEraseBackground(wxEraseEvent& event) {
    // Prevent flicker by doing nothing
    // All drawing is done in onPaint
}

void RenderPanel::onTimer(wxTimerEvent& event) {
    if (timerCallback_) {
        timerCallback_(event);
    }

    // Default behavior: refresh panel
    refreshPanel(false);
}

void RenderPanel::onKeyDown(wxKeyEvent& event) {
    if (keyDownCallback_) {
        keyDownCallback_(event);
    } else {
        event.Skip(); // Allow other handlers to process
    }
}

void RenderPanel::onKeyUp(wxKeyEvent& event) {
    if (keyUpCallback_) {
        keyUpCallback_(event);
    } else {
        event.Skip(); // Allow other handlers to process
    }
}

void RenderPanel::onSize(wxSizeEvent& event) {
    if (resizeCallback_) {
        resizeCallback_(event);
    }

    event.Skip(); // Allow default resize processing
}

wxBitmap RenderPanel::createBitmapFromSurface() const {
    if (!surface_) {
        return wxBitmap();
    }

    bool wasLocked = false;

    // Lock surface if necessary
    if (SDL_MUSTLOCK(surface_)) {
        if (SDL_LockSurface(surface_) < 0) {
            return wxBitmap();
        }
        wasLocked = true;
    }

    // Create bitmap from surface pixels
    wxBitmap bitmap;
    if (surface_->pixels) {
        wxImage image(surface_->w, surface_->h,
                     static_cast<unsigned char*>(surface_->pixels), true);
        bitmap = wxBitmap(image);
    }

    // Unlock surface
    if (wasLocked) {
        SDL_UnlockSurface(surface_);
    }

    return bitmap;
}

bool RenderPanel::lockSurface() {
    if (!surface_ || surfaceLocked_) {
        return false;
    }

    if (SDL_MUSTLOCK(surface_)) {
        if (SDL_LockSurface(surface_) < 0) {
            return false;
        }
    }

    surfaceLocked_ = true;
    return true;
}

void RenderPanel::unlockSurface() {
    if (!surface_ || !surfaceLocked_) {
        return;
    }

    if (SDL_MUSTLOCK(surface_)) {
        SDL_UnlockSurface(surface_);
    }

    surfaceLocked_ = false;
}

void RenderPanel::OnPaint(wxPaintEvent& event) {
    onPaint(event);
}

void RenderPanel::OnEraseBackground(wxEraseEvent& event) {
    onEraseBackground(event);
}

void RenderPanel::OnTimer(wxTimerEvent& event) {
    onTimer(event);
}

void RenderPanel::OnKeyDown(wxKeyEvent& event) {
    onKeyDown(event);
}

void RenderPanel::OnKeyUp(wxKeyEvent& event) {
    onKeyUp(event);
}

void RenderPanel::OnSize(wxSizeEvent& event) {
    onSize(event);
}

void RenderPanel::setupPanel() {
    // Set background style to prevent flicker
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    // Enable focus if requested
    if (canFocus_) {
        SetCanFocus(true);
        SetFocus();
    }
}

void RenderPanel::cleanupSurface() {
    if (surface_ && ownsSurface_) {
        SDL_FreeSurface(surface_);
    }
    surface_ = nullptr;
    surfaceLocked_ = false;
    ownsSurface_ = false;
}

} // namespace framework