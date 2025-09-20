#ifndef FRAMEWORK_UI_APPLICATIONFRAME_H
#define FRAMEWORK_UI_APPLICATIONFRAME_H

#include <wx/wx.h>
#include <string>
#include <map>
#include <functional>
#include <memory>

namespace framework {

// Forward declarations
class RenderPanel;
class MenuActionHandler;

/**
 * @brief Menu item configuration
 */
struct MenuItem {
    int id;                     // Menu item ID
    std::string text;           // Menu text (with accelerators like "&File\tCtrl+F")
    std::string helpText;       // Status bar help text
    bool checkable;             // Can be checked/unchecked
    bool separator;             // Is this a separator

    MenuItem(int id = 0, const std::string& text = "", const std::string& help = "",
             bool checkable = false, bool separator = false)
        : id(id), text(text), helpText(help), checkable(checkable), separator(separator) {}

    static MenuItem Separator() { return MenuItem(0, "", "", false, true); }
};

/**
 * @brief Menu configuration
 */
struct MenuConfig {
    std::string title;              // Menu title
    std::vector<MenuItem> items;    // Menu items

    MenuConfig(const std::string& title = "") : title(title) {}

    void addItem(const MenuItem& item) { items.push_back(item); }
    void addSeparator() { items.push_back(MenuItem::Separator()); }
};

/**
 * @brief Menu action callback type
 */
using MenuActionCallback = std::function<void(wxCommandEvent&)>;

/**
 * @brief Abstract base class for application main window
 *
 * Provides a framework for creating wxWidgets applications with:
 * - Configurable menu system
 * - Status bar support
 * - Render panel integration
 * - Fullscreen mode
 * - Standard window management
 */
class ApplicationFrame : public wxFrame {
public:
    /**
     * @brief Constructor
     *
     * @param title Window title
     * @param pos Initial position
     * @param size Initial size
     * @param style Window style flags
     */
    ApplicationFrame(const std::string& title,
                    const wxPoint& pos = wxDefaultPosition,
                    const wxSize& size = wxDefaultSize,
                    long style = wxDEFAULT_FRAME_STYLE);

    /**
     * @brief Destructor
     */
    virtual ~ApplicationFrame();

    // Menu system
    /**
     * @brief Add menu to menu bar
     * @param config Menu configuration
     */
    void addMenu(const MenuConfig& config);

    /**
     * @brief Register menu action handler
     * @param menuId Menu item ID
     * @param callback Function to call when menu is activated
     */
    void registerMenuAction(int menuId, MenuActionCallback callback);

    /**
     * @brief Enable/disable menu item
     * @param menuId Menu item ID
     * @param enabled true to enable, false to disable
     */
    void setMenuItemEnabled(int menuId, bool enabled);

    /**
     * @brief Check/uncheck menu item
     * @param menuId Menu item ID
     * @param checked true to check, false to uncheck
     */
    void setMenuItemChecked(int menuId, bool checked);

    /**
     * @brief Update menu item text
     * @param menuId Menu item ID
     * @param text New text
     */
    void setMenuItemText(int menuId, const std::string& text);

    // Status bar
    /**
     * @brief Create status bar with specified fields
     * @param fieldCount Number of status bar fields
     * @param widths Array of field widths (-1 for variable width)
     */
    void createStatusBar(int fieldCount = 1, const int* widths = nullptr);

    /**
     * @brief Set status bar text
     * @param text Text to display
     * @param field Field index (0-based)
     */
    void setStatusText(const std::string& text, int field = 0);

    // Render panel management
    /**
     * @brief Set the main render panel
     * @param panel Render panel (ownership transferred)
     */
    void setRenderPanel(std::unique_ptr<RenderPanel> panel);

    /**
     * @brief Get current render panel
     * @return Pointer to render panel or nullptr
     */
    RenderPanel* getRenderPanel() const { return renderPanel_.get(); }

    // Window management
    /**
     * @brief Toggle fullscreen mode
     */
    void toggleFullscreen();

    /**
     * @brief Set fullscreen mode
     * @param fullscreen true for fullscreen, false for windowed
     */
    void setFullscreen(bool fullscreen);

    /**
     * @brief Check if window is fullscreen
     * @return true if fullscreen
     */
    bool isFullscreen() const { return isFullscreen_; }

    /**
     * @brief Center window on screen
     */
    void centerOnScreen();

    /**
     * @brief Set minimum window size
     * @param size Minimum size
     */
    void setMinimumSize(const wxSize& size);

    /**
     * @brief Set window icon
     * @param iconPath Path to icon file
     */
    void setWindowIcon(const std::string& iconPath);

    // Configuration
    /**
     * @brief Save window configuration
     * @param configName Configuration section name
     */
    void saveWindowConfig(const std::string& configName = "Window");

    /**
     * @brief Load window configuration
     * @param configName Configuration section name
     */
    void loadWindowConfig(const std::string& configName = "Window");

protected:
    // Virtual methods for customization
    /**
     * @brief Called when window is being closed
     * @param event Close event
     * @return true to allow close, false to prevent
     */
    virtual bool onClosing(wxCloseEvent& event);

    /**
     * @brief Called when window gains/loses focus
     * @param event Focus event
     */
    virtual void onFocusChanged(wxFocusEvent& event);

    /**
     * @brief Called when window is resized
     * @param event Size event
     */
    virtual void onResize(wxSizeEvent& event);

    /**
     * @brief Called when key is pressed
     * @param event Key event
     */
    virtual void onKeyDown(wxKeyEvent& event);

    /**
     * @brief Create default menus
     * Override to customize default menu structure
     */
    virtual void createDefaultMenus();

    /**
     * @brief Initialize window layout
     * Override to customize window layout
     */
    virtual void initializeLayout();

private:
    // Event handlers
    void OnClose(wxCloseEvent& event);
    void OnMenuAction(wxCommandEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void OnActivate(wxActivateEvent& event);

    // Helper methods
    void setupEventHandlers();
    void updateLayout();

    // Member variables
    std::unique_ptr<RenderPanel> renderPanel_;
    std::map<int, MenuActionCallback> menuActions_;

    wxMenuBar* menuBar_;
    wxStatusBar* statusBar_;
    wxBoxSizer* mainSizer_;

    bool isFullscreen_;
    wxSize windowedSize_;
    wxPoint windowedPosition_;

    DECLARE_EVENT_TABLE()
};

/**
 * @brief Standard menu IDs
 */
enum StandardMenuId {
    // File menu
    MENU_FILE_NEW = wxID_NEW,
    MENU_FILE_OPEN = wxID_OPEN,
    MENU_FILE_SAVE = wxID_SAVE,
    MENU_FILE_SAVEAS = wxID_SAVEAS,
    MENU_FILE_CLOSE = wxID_CLOSE,
    MENU_FILE_EXIT = wxID_EXIT,

    // Edit menu
    MENU_EDIT_UNDO = wxID_UNDO,
    MENU_EDIT_REDO = wxID_REDO,
    MENU_EDIT_CUT = wxID_CUT,
    MENU_EDIT_COPY = wxID_COPY,
    MENU_EDIT_PASTE = wxID_PASTE,
    MENU_EDIT_SELECTALL = wxID_SELECTALL,

    // View menu
    MENU_VIEW_FULLSCREEN = 1000,
    MENU_VIEW_STATUSBAR,
    MENU_VIEW_ZOOM_IN,
    MENU_VIEW_ZOOM_OUT,
    MENU_VIEW_ZOOM_RESET,

    // Help menu
    MENU_HELP_CONTENTS = wxID_HELP,
    MENU_HELP_ABOUT = wxID_ABOUT,

    // Custom range starts here
    MENU_CUSTOM_START = 2000
};

} // namespace framework

#endif // FRAMEWORK_UI_APPLICATIONFRAME_H