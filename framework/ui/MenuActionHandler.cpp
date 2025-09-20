#include "MenuActionHandler.h"
#include <algorithm>
#include <sstream>

namespace framework {

MenuActionHandler::MenuActionHandler() {
    // Constructor implementation
}

bool MenuActionHandler::registerAction(const ActionConfig& config, ActionCallback callback) {
    if (config.id == 0 || hasAction(config.id)) {
        return false; // Invalid ID or already exists
    }

    actions_[config.id] = config;
    callbacks_[config.id] = callback;

    // Register keyboard shortcut if specified
    if (config.keyCode != WXK_NONE) {
        registerShortcut(config.keyCode, config.modifiers, config.id);
    }

    return true;
}

void MenuActionHandler::unregisterAction(ActionId actionId) {
    auto actionIt = actions_.find(actionId);
    if (actionIt == actions_.end()) {
        return;
    }

    const ActionConfig& config = actionIt->second;

    // Remove keyboard shortcut if any
    if (config.keyCode != WXK_NONE) {
        unregisterShortcut(config.keyCode, config.modifiers);
    }

    // Remove from maps
    actions_.erase(actionIt);
    callbacks_.erase(actionId);
}

bool MenuActionHandler::registerShortcut(wxKeyCode keyCode, int modifiers, ActionId actionId) {
    if (keyCode == WXK_NONE || actionId == 0) {
        return false;
    }

    // Check if shortcut already exists
    for (const auto& shortcut : shortcuts_) {
        if (shortcut.matches(keyCode, modifiers)) {
            return false; // Shortcut already registered
        }
    }

    shortcuts_.emplace_back(keyCode, modifiers, actionId);
    return true;
}

bool MenuActionHandler::registerShortcut(wxKeyCode keyCode, int modifiers, ShortcutCallback callback) {
    if (keyCode == WXK_NONE || !callback) {
        return false;
    }

    std::string key = makeShortcutKey(keyCode, modifiers);

    // Check if shortcut already exists
    if (customShortcuts_.find(key) != customShortcuts_.end()) {
        return false; // Shortcut already registered
    }

    customShortcuts_[key] = callback;
    return true;
}

void MenuActionHandler::unregisterShortcut(wxKeyCode keyCode, int modifiers) {
    // Remove from action shortcuts
    shortcuts_.erase(
        std::remove_if(shortcuts_.begin(), shortcuts_.end(),
                      [keyCode, modifiers](const ShortcutKey& shortcut) {
                          return shortcut.matches(keyCode, modifiers);
                      }),
        shortcuts_.end());

    // Remove from custom shortcuts
    std::string key = makeShortcutKey(keyCode, modifiers);
    customShortcuts_.erase(key);
}

bool MenuActionHandler::executeAction(ActionId actionId, wxCommandEvent* event) {
    auto callbackIt = callbacks_.find(actionId);
    if (callbackIt == callbacks_.end()) {
        return false; // Action not found
    }

    auto actionIt = actions_.find(actionId);
    if (actionIt == actions_.end() || !actionIt->second.enabled) {
        return false; // Action disabled
    }

    // Create dummy event if none provided
    wxCommandEvent dummyEvent(wxEVT_MENU, actionId);
    wxCommandEvent& eventRef = event ? *event : dummyEvent;

    // Toggle check state for checkable actions
    if (actionIt->second.checkable) {
        actionIt->second.checked = !actionIt->second.checked;
    }

    // Execute callback
    callbackIt->second(eventRef);
    return true;
}

bool MenuActionHandler::handleShortcut(wxKeyEvent& event) {
    wxKeyCode keyCode = static_cast<wxKeyCode>(event.GetKeyCode());
    int modifiers = 0;

    // Convert wxWidgets modifiers
    if (event.ControlDown()) modifiers |= wxMOD_CONTROL;
    if (event.AltDown()) modifiers |= wxMOD_ALT;
    if (event.ShiftDown()) modifiers |= wxMOD_SHIFT;
    if (event.MetaDown()) modifiers |= wxMOD_META;

    // Check custom shortcuts first
    std::string key = makeShortcutKey(keyCode, modifiers);
    auto customIt = customShortcuts_.find(key);
    if (customIt != customShortcuts_.end()) {
        customIt->second(event);
        return true;
    }

    // Check action shortcuts
    for (const auto& shortcut : shortcuts_) {
        if (shortcut.matches(keyCode, modifiers)) {
            return executeAction(shortcut.actionId);
        }
    }

    return false; // No shortcut found
}

bool MenuActionHandler::handleMenuCommand(wxCommandEvent& event) {
    ActionId actionId = event.GetId();
    return executeAction(actionId, &event);
}

void MenuActionHandler::setActionEnabled(ActionId actionId, bool enabled) {
    auto it = actions_.find(actionId);
    if (it != actions_.end()) {
        it->second.enabled = enabled;
    }
}

bool MenuActionHandler::isActionEnabled(ActionId actionId) const {
    auto it = actions_.find(actionId);
    return (it != actions_.end()) ? it->second.enabled : false;
}

void MenuActionHandler::setActionChecked(ActionId actionId, bool checked) {
    auto it = actions_.find(actionId);
    if (it != actions_.end() && it->second.checkable) {
        it->second.checked = checked;
    }
}

bool MenuActionHandler::isActionChecked(ActionId actionId) const {
    auto it = actions_.find(actionId);
    return (it != actions_.end()) ? it->second.checked : false;
}

void MenuActionHandler::toggleActionChecked(ActionId actionId) {
    auto it = actions_.find(actionId);
    if (it != actions_.end() && it->second.checkable) {
        it->second.checked = !it->second.checked;
    }
}

const ActionConfig* MenuActionHandler::getActionConfig(ActionId actionId) const {
    auto it = actions_.find(actionId);
    return (it != actions_.end()) ? &it->second : nullptr;
}

std::vector<ActionConfig> MenuActionHandler::getAllActions() const {
    std::vector<ActionConfig> result;
    result.reserve(actions_.size());

    for (const auto& pair : actions_) {
        result.push_back(pair.second);
    }

    return result;
}

bool MenuActionHandler::hasAction(ActionId actionId) const {
    return actions_.find(actionId) != actions_.end();
}

void MenuActionHandler::clear() {
    actions_.clear();
    callbacks_.clear();
    shortcuts_.clear();
    customShortcuts_.clear();
}

std::string MenuActionHandler::getShortcutText(ActionId actionId) const {
    auto it = actions_.find(actionId);
    if (it == actions_.end() || it->second.keyCode == WXK_NONE) {
        return "";
    }

    const ActionConfig& config = it->second;
    return modifiersToString(config.modifiers) + keyCodeToString(config.keyCode);
}

ActionId MenuActionHandler::findActionByShortcut(wxKeyCode keyCode, int modifiers) const {
    for (const auto& shortcut : shortcuts_) {
        if (shortcut.matches(keyCode, modifiers)) {
            return shortcut.actionId;
        }
    }
    return 0; // Not found
}

std::string MenuActionHandler::modifiersToString(int modifiers) const {
    std::string result;

    if (modifiers & wxMOD_CONTROL) {
        result += "Ctrl+";
    }
    if (modifiers & wxMOD_ALT) {
        result += "Alt+";
    }
    if (modifiers & wxMOD_SHIFT) {
        result += "Shift+";
    }
    if (modifiers & wxMOD_META) {
#ifdef __WXMAC__
        result += "Cmd+";
#else
        result += "Meta+";
#endif
    }

    return result;
}

std::string MenuActionHandler::keyCodeToString(wxKeyCode keyCode) const {
    switch (keyCode) {
        case WXK_BACK: return "Backspace";
        case WXK_TAB: return "Tab";
        case WXK_RETURN: return "Enter";
        case WXK_ESCAPE: return "Esc";
        case WXK_SPACE: return "Space";
        case WXK_DELETE: return "Delete";
        case WXK_INSERT: return "Insert";
        case WXK_HOME: return "Home";
        case WXK_END: return "End";
        case WXK_PAGEUP: return "Page Up";
        case WXK_PAGEDOWN: return "Page Down";
        case WXK_LEFT: return "Left";
        case WXK_UP: return "Up";
        case WXK_RIGHT: return "Right";
        case WXK_DOWN: return "Down";
        case WXK_F1: return "F1";
        case WXK_F2: return "F2";
        case WXK_F3: return "F3";
        case WXK_F4: return "F4";
        case WXK_F5: return "F5";
        case WXK_F6: return "F6";
        case WXK_F7: return "F7";
        case WXK_F8: return "F8";
        case WXK_F9: return "F9";
        case WXK_F10: return "F10";
        case WXK_F11: return "F11";
        case WXK_F12: return "F12";
        default:
            if (keyCode >= 32 && keyCode <= 126) {
                return std::string(1, static_cast<char>(keyCode));
            } else {
                std::ostringstream oss;
                oss << "Key" << keyCode;
                return oss.str();
            }
    }
}

std::string MenuActionHandler::makeShortcutKey(wxKeyCode keyCode, int modifiers) const {
    return modifiersToString(modifiers) + keyCodeToString(keyCode);
}

} // namespace framework