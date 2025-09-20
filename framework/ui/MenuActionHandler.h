#ifndef FRAMEWORK_UI_MENUACTIONHANDLER_H
#define FRAMEWORK_UI_MENUACTIONHANDLER_H

#include <wx/wx.h>
#include <map>
#include <string>
#include <functional>
#include <vector>

namespace framework {

/**
 * @brief Action identifier type
 */
using ActionId = int;

/**
 * @brief Menu action callback function type
 */
using ActionCallback = std::function<void(wxCommandEvent&)>;

/**
 * @brief Keyboard shortcut callback function type
 */
using ShortcutCallback = std::function<void(wxKeyEvent&)>;

/**
 * @brief Action configuration structure
 */
struct ActionConfig {
    ActionId id;                    // Unique action identifier
    std::string name;               // Action name
    std::string description;        // Action description
    std::string menuText;           // Menu text (with accelerator)
    std::string statusText;         // Status bar help text
    std::string iconPath;           // Optional icon path
    wxKeyCode keyCode;              // Primary key
    int modifiers;                  // Key modifiers (wxMOD_*)
    bool enabled;                   // Is action enabled
    bool checkable;                 // Can be checked/unchecked
    bool checked;                   // Current check state

    ActionConfig(ActionId actionId = 0,
                 const std::string& actionName = "",
                 const std::string& desc = "")
        : id(actionId), name(actionName), description(desc),
          keyCode(WXK_NONE), modifiers(wxMOD_NONE),
          enabled(true), checkable(false), checked(false) {}

    /**
     * @brief Set keyboard shortcut
     * @param key Key code
     * @param mods Modifier flags
     * @return Reference to this config for chaining
     */
    ActionConfig& setShortcut(wxKeyCode key, int mods = wxMOD_NONE) {
        keyCode = key;
        modifiers = mods;
        return *this;
    }

    /**
     * @brief Set menu text with accelerator
     * @param text Menu text (e.g. "&Open...\tCtrl+O")
     * @return Reference to this config for chaining
     */
    ActionConfig& setMenuText(const std::string& text) {
        menuText = text;
        return *this;
    }

    /**
     * @brief Set status bar text
     * @param text Status bar help text
     * @return Reference to this config for chaining
     */
    ActionConfig& setStatusText(const std::string& text) {
        statusText = text;
        return *this;
    }

    /**
     * @brief Set icon path
     * @param path Icon file path
     * @return Reference to this config for chaining
     */
    ActionConfig& setIcon(const std::string& path) {
        iconPath = path;
        return *this;
    }

    /**
     * @brief Make action checkable
     * @param isCheckable Whether action can be checked
     * @param defaultChecked Default check state
     * @return Reference to this config for chaining
     */
    ActionConfig& setCheckable(bool isCheckable, bool defaultChecked = false) {
        checkable = isCheckable;
        checked = defaultChecked;
        return *this;
    }

    /**
     * @brief Set enabled state
     * @param isEnabled Whether action is enabled
     * @return Reference to this config for chaining
     */
    ActionConfig& setEnabled(bool isEnabled) {
        enabled = isEnabled;
        return *this;
    }
};

/**
 * @brief Shortcut key information
 */
struct ShortcutKey {
    wxKeyCode keyCode;
    int modifiers;
    ActionId actionId;

    ShortcutKey(wxKeyCode key = WXK_NONE, int mods = wxMOD_NONE, ActionId id = 0)
        : keyCode(key), modifiers(mods), actionId(id) {}

    bool matches(wxKeyCode key, int mods) const {
        return keyCode == key && modifiers == mods;
    }
};

/**
 * @brief Central menu action management system
 *
 * Provides a unified system for managing application actions, including:
 * - Menu item registration and management
 * - Keyboard shortcut handling
 * - Action state management (enabled/disabled, checked/unchecked)
 * - Action dispatching with callbacks
 */
class MenuActionHandler {
public:
    /**
     * @brief Constructor
     */
    MenuActionHandler();

    /**
     * @brief Destructor
     */
    ~MenuActionHandler() = default;

    /**
     * @brief Register an action
     * @param config Action configuration
     * @param callback Function to call when action is triggered
     * @return true if registration successful
     */
    bool registerAction(const ActionConfig& config, ActionCallback callback);

    /**
     * @brief Unregister an action
     * @param actionId Action identifier
     */
    void unregisterAction(ActionId actionId);

    /**
     * @brief Register a keyboard shortcut
     * @param keyCode Key code
     * @param modifiers Key modifiers
     * @param actionId Action to trigger
     * @return true if registration successful
     */
    bool registerShortcut(wxKeyCode keyCode, int modifiers, ActionId actionId);

    /**
     * @brief Register a custom shortcut callback
     * @param keyCode Key code
     * @param modifiers Key modifiers
     * @param callback Function to call
     * @return true if registration successful
     */
    bool registerShortcut(wxKeyCode keyCode, int modifiers, ShortcutCallback callback);

    /**
     * @brief Unregister a keyboard shortcut
     * @param keyCode Key code
     * @param modifiers Key modifiers
     */
    void unregisterShortcut(wxKeyCode keyCode, int modifiers);

    /**
     * @brief Execute an action by ID
     * @param actionId Action identifier
     * @param event Optional command event
     * @return true if action was found and executed
     */
    bool executeAction(ActionId actionId, wxCommandEvent* event = nullptr);

    /**
     * @brief Handle keyboard shortcut
     * @param event Key event
     * @return true if shortcut was handled
     */
    bool handleShortcut(wxKeyEvent& event);

    /**
     * @brief Handle menu command
     * @param event Command event
     * @return true if command was handled
     */
    bool handleMenuCommand(wxCommandEvent& event);

    /**
     * @brief Set action enabled state
     * @param actionId Action identifier
     * @param enabled New enabled state
     */
    void setActionEnabled(ActionId actionId, bool enabled);

    /**
     * @brief Get action enabled state
     * @param actionId Action identifier
     * @return true if action is enabled
     */
    bool isActionEnabled(ActionId actionId) const;

    /**
     * @brief Set action checked state
     * @param actionId Action identifier
     * @param checked New checked state
     */
    void setActionChecked(ActionId actionId, bool checked);

    /**
     * @brief Get action checked state
     * @param actionId Action identifier
     * @return true if action is checked
     */
    bool isActionChecked(ActionId actionId) const;

    /**
     * @brief Toggle action checked state
     * @param actionId Action identifier
     */
    void toggleActionChecked(ActionId actionId);

    /**
     * @brief Get action configuration
     * @param actionId Action identifier
     * @return Pointer to config or nullptr if not found
     */
    const ActionConfig* getActionConfig(ActionId actionId) const;

    /**
     * @brief Get all registered actions
     * @return Vector of action configurations
     */
    std::vector<ActionConfig> getAllActions() const;

    /**
     * @brief Check if action is registered
     * @param actionId Action identifier
     * @return true if action exists
     */
    bool hasAction(ActionId actionId) const;

    /**
     * @brief Clear all actions and shortcuts
     */
    void clear();

    /**
     * @brief Get shortcut text for action
     * @param actionId Action identifier
     * @return Shortcut text (e.g. "Ctrl+O") or empty string
     */
    std::string getShortcutText(ActionId actionId) const;

    /**
     * @brief Find action by shortcut
     * @param keyCode Key code
     * @param modifiers Key modifiers
     * @return Action ID or 0 if not found
     */
    ActionId findActionByShortcut(wxKeyCode keyCode, int modifiers) const;

private:
    std::map<ActionId, ActionConfig> actions_;              // Action configurations
    std::map<ActionId, ActionCallback> callbacks_;          // Action callbacks
    std::vector<ShortcutKey> shortcuts_;                    // Keyboard shortcuts
    std::map<std::string, ShortcutCallback> customShortcuts_; // Custom shortcut callbacks

    /**
     * @brief Convert key modifiers to string
     * @param modifiers Modifier flags
     * @return Modifier string (e.g. "Ctrl+")
     */
    std::string modifiersToString(int modifiers) const;

    /**
     * @brief Convert key code to string
     * @param keyCode Key code
     * @return Key name string
     */
    std::string keyCodeToString(wxKeyCode keyCode) const;

    /**
     * @brief Generate shortcut key string
     * @param keyCode Key code
     * @param modifiers Modifier flags
     * @return Shortcut string for map key
     */
    std::string makeShortcutKey(wxKeyCode keyCode, int modifiers) const;
};

} // namespace framework

#endif // FRAMEWORK_UI_MENUACTIONHANDLER_H