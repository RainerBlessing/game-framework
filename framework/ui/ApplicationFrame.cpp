#include "ApplicationFrame.h"
#include "RenderPanel.h"
#include <wx/config.h>
#include <wx/icon.h>

namespace framework {

BEGIN_EVENT_TABLE(ApplicationFrame, wxFrame)
    EVT_CLOSE(ApplicationFrame::OnClose)
    EVT_MENU(wxID_ANY, ApplicationFrame::OnMenuAction)
    EVT_SIZE(ApplicationFrame::OnSize)
    EVT_KEY_DOWN(ApplicationFrame::OnKeyDown)
    EVT_ACTIVATE(ApplicationFrame::OnActivate)
END_EVENT_TABLE()

ApplicationFrame::ApplicationFrame(const std::string& title,
                                 const wxPoint& pos,
                                 const wxSize& size,
                                 long style)
    : wxFrame(nullptr, wxID_ANY, wxString::FromUTF8(title.c_str()), pos, size, style),
      renderPanel_(nullptr), menuBar_(nullptr), statusBar_(nullptr),
      mainSizer_(nullptr), isFullscreen_(false) {

    // Initialize menu bar
    menuBar_ = new wxMenuBar();
    SetMenuBar(menuBar_);

    // Create main sizer
    mainSizer_ = new wxBoxSizer(wxVERTICAL);
    SetSizer(mainSizer_);

    // Create default menus and layout
    createDefaultMenus();
    initializeLayout();

    setupEventHandlers();
}

ApplicationFrame::~ApplicationFrame() {
    // Cleanup is handled automatically by wxWidgets
}

void ApplicationFrame::addMenu(const MenuConfig& config) {
    wxMenu* menu = new wxMenu();

    for (const auto& item : config.items) {
        if (item.separator) {
            menu->AppendSeparator();
        } else {
            wxString text = wxString::FromUTF8(item.text.c_str());
            wxString help = wxString::FromUTF8(item.helpText.c_str());

            if (item.checkable) {
                menu->AppendCheckItem(item.id, text, help);
            } else {
                menu->Append(item.id, text, help);
            }
        }
    }

    menuBar_->Append(menu, wxString::FromUTF8(config.title.c_str()));
}

void ApplicationFrame::registerMenuAction(int menuId, MenuActionCallback callback) {
    menuActions_[menuId] = callback;
}

void ApplicationFrame::setMenuItemEnabled(int menuId, bool enabled) {
    wxMenuItem* item = menuBar_->FindItem(menuId);
    if (item) {
        item->Enable(enabled);
    }
}

void ApplicationFrame::setMenuItemChecked(int menuId, bool checked) {
    wxMenuItem* item = menuBar_->FindItem(menuId);
    if (item && item->IsCheckable()) {
        item->Check(checked);
    }
}

void ApplicationFrame::setMenuItemText(int menuId, const std::string& text) {
    wxMenuItem* item = menuBar_->FindItem(menuId);
    if (item) {
        item->SetItemLabel(wxString::FromUTF8(text.c_str()));
    }
}

void ApplicationFrame::createStatusBar(int fieldCount, const int* widths) {
    statusBar_ = CreateStatusBar(fieldCount);
    if (statusBar_ && widths) {
        statusBar_->SetStatusWidths(fieldCount, widths);
    }
}

void ApplicationFrame::setStatusText(const std::string& text, int field) {
    if (statusBar_) {
        statusBar_->SetStatusText(wxString::FromUTF8(text.c_str()), field);
    }
}

void ApplicationFrame::setRenderPanel(std::unique_ptr<RenderPanel> panel) {
    if (renderPanel_) {
        mainSizer_->Detach(renderPanel_.get());
        renderPanel_->Destroy();
    }

    renderPanel_ = std::move(panel);

    if (renderPanel_) {
        mainSizer_->Add(renderPanel_.get(), 1, wxEXPAND | wxALL, 5);
        updateLayout();
    }
}

void ApplicationFrame::toggleFullscreen() {
    setFullscreen(!isFullscreen_);
}

void ApplicationFrame::setFullscreen(bool fullscreen) {
    if (fullscreen == isFullscreen_) {
        return;
    }

    if (fullscreen) {
        // Save current window state
        windowedSize_ = GetSize();
        windowedPosition_ = GetPosition();

        // Go fullscreen
        ShowFullScreen(true, wxFULLSCREEN_ALL);
    } else {
        // Exit fullscreen
        ShowFullScreen(false);

        // Restore window state
        SetSize(windowedSize_);
        SetPosition(windowedPosition_);
    }

    isFullscreen_ = fullscreen;
}

void ApplicationFrame::centerOnScreen() {
    Center(wxBOTH);
}

void ApplicationFrame::setMinimumSize(const wxSize& size) {
    SetMinSize(size);
}

void ApplicationFrame::setWindowIcon(const std::string& iconPath) {
    wxIcon icon;
    if (icon.LoadFile(wxString::FromUTF8(iconPath.c_str()), wxBITMAP_TYPE_ANY)) {
        SetIcon(icon);
    }
}

void ApplicationFrame::saveWindowConfig(const std::string& configName) {
    wxConfig config;
    config.SetPath(wxString::FromUTF8(("/" + configName).c_str()));

    if (!isFullscreen_) {
        wxPoint pos = GetPosition();
        wxSize size = GetSize();

        config.Write("PosX", pos.x);
        config.Write("PosY", pos.y);
        config.Write("Width", size.x);
        config.Write("Height", size.y);
    }

    config.Write("Fullscreen", isFullscreen_);
    config.Write("Maximized", IsMaximized());
}

void ApplicationFrame::loadWindowConfig(const std::string& configName) {
    wxConfig config;
    config.SetPath(wxString::FromUTF8(("/" + configName).c_str()));

    bool fullscreen = false;
    bool maximized = false;

    config.Read("Fullscreen", &fullscreen, false);
    config.Read("Maximized", &maximized, false);

    if (!fullscreen) {
        int x, y, width, height;
        if (config.Read("PosX", &x, -1) &&
            config.Read("PosY", &y, -1) &&
            config.Read("Width", &width, -1) &&
            config.Read("Height", &height, -1)) {

            SetPosition(wxPoint(x, y));
            SetSize(wxSize(width, height));
        }

        if (maximized) {
            Maximize();
        }
    } else {
        setFullscreen(true);
    }
}

bool ApplicationFrame::onClosing(wxCloseEvent& event) {
    // Default implementation allows closing
    return true;
}

void ApplicationFrame::onFocusChanged(wxFocusEvent& event) {
    // Default implementation does nothing
    event.Skip();
}

void ApplicationFrame::onResize(wxSizeEvent& event) {
    // Default implementation does nothing
    event.Skip();
}

void ApplicationFrame::onKeyDown(wxKeyEvent& event) {
    // Handle common key shortcuts
    if (event.GetKeyCode() == WXK_F11) {
        toggleFullscreen();
        return;
    }

    // Let child windows handle other keys
    event.Skip();
}

void ApplicationFrame::createDefaultMenus() {
    // File menu
    MenuConfig fileMenu("&File");
    fileMenu.addItem(MenuItem(MENU_FILE_OPEN, "&Open...\tCtrl+O", "Open a file"));
    fileMenu.addSeparator();
    fileMenu.addItem(MenuItem(MENU_FILE_EXIT, "E&xit\tAlt+F4", "Exit the application"));
    addMenu(fileMenu);

    // View menu
    MenuConfig viewMenu("&View");
    viewMenu.addItem(MenuItem(MENU_VIEW_FULLSCREEN, "&Fullscreen\tF11", "Toggle fullscreen mode"));
    addMenu(viewMenu);

    // Help menu
    MenuConfig helpMenu("&Help");
    helpMenu.addItem(MenuItem(MENU_HELP_ABOUT, "&About...", "Show application information"));
    addMenu(helpMenu);

    // Register default actions
    registerMenuAction(MENU_FILE_EXIT, [this](wxCommandEvent&) {
        Close();
    });

    registerMenuAction(MENU_VIEW_FULLSCREEN, [this](wxCommandEvent&) {
        toggleFullscreen();
    });

    registerMenuAction(MENU_HELP_ABOUT, [this](wxCommandEvent&) {
        wxMessageBox("Framework Application\nBuilt with wxWidgets",
                    "About", wxOK | wxICON_INFORMATION, this);
    });
}

void ApplicationFrame::initializeLayout() {
    // Default layout is just the main sizer
    // Subclasses can override to customize
    updateLayout();
}

void ApplicationFrame::OnClose(wxCloseEvent& event) {
    if (onClosing(event)) {
        saveWindowConfig();
        event.Skip(); // Allow default close processing
    } else {
        event.Veto(); // Prevent closing
    }
}

void ApplicationFrame::OnMenuAction(wxCommandEvent& event) {
    int menuId = event.GetId();
    auto it = menuActions_.find(menuId);

    if (it != menuActions_.end()) {
        it->second(event);
    } else {
        event.Skip(); // Let other handlers process unhandled menu events
    }
}

void ApplicationFrame::OnSize(wxSizeEvent& event) {
    updateLayout();
    onResize(event);
}

void ApplicationFrame::OnKeyDown(wxKeyEvent& event) {
    onKeyDown(event);
}

void ApplicationFrame::OnActivate(wxActivateEvent& event) {
    // Handle focus changes
    wxFocusEvent focusEvent(event.GetActive() ? wxEVT_SET_FOCUS : wxEVT_KILL_FOCUS);
    onFocusChanged(focusEvent);
    event.Skip();
}

void ApplicationFrame::setupEventHandlers() {
    // Additional event setup can be done here
    // Currently handled by event table
}

void ApplicationFrame::updateLayout() {
    if (mainSizer_) {
        mainSizer_->Layout();
    }
}

} // namespace framework