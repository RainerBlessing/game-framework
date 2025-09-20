#include "KeyMapper.h"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace framework {

KeyMapper::KeyMapper() {
    initializeDefaults();
}

void KeyMapper::initializeDefaults() {
    clear();
    createSystemDefaults();
    createGameDefaults();
    updateReverseMappings();
}

void KeyMapper::mapKey(int scancode, ActionId action, const std::string& name,
                      const std::string& description) {
    keyMappings_[scancode] = KeyMapping(scancode, action, name, description);
    updateReverseMappings();
}

void KeyMapper::unmapKey(int scancode) {
    keyMappings_.erase(scancode);
    updateReverseMappings();
}

ActionId KeyMapper::getAction(int scancode) const {
    auto it = keyMappings_.find(scancode);
    return (it != keyMappings_.end()) ? it->second.action : 0;
}

const KeyMapping* KeyMapper::getMapping(int scancode) const {
    auto it = keyMappings_.find(scancode);
    return (it != keyMappings_.end()) ? &it->second : nullptr;
}

std::vector<KeyMapping> KeyMapper::getAllMappings() const {
    std::vector<KeyMapping> mappings;
    mappings.reserve(keyMappings_.size());

    for (const auto& pair : keyMappings_) {
        mappings.push_back(pair.second);
    }

    return mappings;
}

int KeyMapper::getKeyForAction(ActionId action) const {
    auto it = actionToKey_.find(action);
    return (it != actionToKey_.end()) ? it->second : -1;
}

bool KeyMapper::isMapped(int scancode) const {
    return keyMappings_.find(scancode) != keyMappings_.end();
}

bool KeyMapper::isActionMapped(ActionId action) const {
    return actionToKey_.find(action) != actionToKey_.end();
}

void KeyMapper::clear() {
    keyMappings_.clear();
    actionToKey_.clear();
}

bool KeyMapper::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return loadFromString(buffer.str());
}

bool KeyMapper::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << saveToString();
    file.close();

    return file.good();
}

bool KeyMapper::loadFromString(const std::string& configString) {
    // Simple format: scancode:action:name:description per line
    // For now, implement a basic parser - could be enhanced with JSON later

    std::istringstream stream(configString);
    std::string line;

    clear();

    while (std::getline(stream, line)) {
        if (line.empty() || line[0] == '#') {
            continue; // Skip empty lines and comments
        }

        std::istringstream lineStream(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(lineStream, token, ':')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 2) {
            try {
                int scancode = std::stoi(tokens[0]);
                ActionId action = std::stoi(tokens[1]);
                std::string name = (tokens.size() > 2) ? tokens[2] : "";
                std::string description = (tokens.size() > 3) ? tokens[3] : "";

                mapKey(scancode, action, name, description);
            } catch (const std::exception&) {
                // Skip invalid lines
                continue;
            }
        }
    }

    return true;
}

std::string KeyMapper::saveToString() const {
    std::ostringstream stream;
    stream << "# Key Mappings Configuration\n";
    stream << "# Format: scancode:action:name:description\n\n";

    for (const auto& pair : keyMappings_) {
        const KeyMapping& mapping = pair.second;
        stream << mapping.scancode << ":" << mapping.action << ":"
               << mapping.name << ":" << mapping.description << "\n";
    }

    return stream.str();
}

std::string KeyMapper::getKeyName(int scancode) {
    const char* name = SDL_GetScancodeName(static_cast<SDL_Scancode>(scancode));
    return name ? std::string(name) : "Unknown";
}

int KeyMapper::getScancodeFromName(const std::string& keyName) {
    SDL_Scancode scancode = SDL_GetScancodeFromName(keyName.c_str());
    return (scancode != SDL_SCANCODE_UNKNOWN) ? static_cast<int>(scancode) : -1;
}

ActionId KeyMapper::checkConflict(int scancode, ActionId action) const {
    // Check if the scancode is already mapped to a different action
    auto it = keyMappings_.find(scancode);
    if (it != keyMappings_.end() && it->second.action != action) {
        return it->second.action;
    }

    // Check if the action is already mapped to a different key
    auto actionIt = actionToKey_.find(action);
    if (actionIt != actionToKey_.end() && actionIt->second != scancode) {
        return action; // Same action, different key
    }

    return 0; // No conflict
}

bool KeyMapper::resolveConflict(int scancode, ActionId newAction, bool reassignConflict) {
    ActionId conflictingAction = checkConflict(scancode, newAction);

    if (conflictingAction == 0) {
        // No conflict, just map normally
        mapKey(scancode, newAction);
        return true;
    }

    if (reassignConflict) {
        // Try to find an unused key for the conflicting action
        // This is a simplified implementation
        auto it = keyMappings_.find(scancode);
        if (it != keyMappings_.end()) {
            KeyMapping oldMapping = it->second;
            unmapKey(scancode);

            // Find a new key for the old action (simplified approach)
            for (int newScancode = SDL_SCANCODE_F13; newScancode <= SDL_SCANCODE_F24; ++newScancode) {
                if (!isMapped(newScancode)) {
                    mapKey(newScancode, oldMapping.action, oldMapping.name, oldMapping.description);
                    break;
                }
            }
        }
    } else {
        // Just overwrite the existing mapping
        unmapKey(scancode);
    }

    mapKey(scancode, newAction);
    return true;
}

void KeyMapper::updateReverseMappings() {
    actionToKey_.clear();

    for (const auto& pair : keyMappings_) {
        actionToKey_[pair.second.action] = pair.first;
    }
}

void KeyMapper::createGameDefaults() {
    // Movement keys (based on original sdlpanel.cpp)
    mapKey(SDL_SCANCODE_UP, 100, "Move Up", "Move character up");
    mapKey(SDL_SCANCODE_DOWN, 101, "Move Down", "Move character down");
    mapKey(SDL_SCANCODE_LEFT, 102, "Move Left", "Move character left");
    mapKey(SDL_SCANCODE_RIGHT, 103, "Move Right", "Move character right");

    // Action keys
    mapKey(SDL_SCANCODE_LCTRL, 110, "Action", "Primary action button");
    mapKey(SDL_SCANCODE_RCTRL, 110, "Action Alt", "Alternative action button");
    mapKey(SDL_SCANCODE_SPACE, 111, "Jump/Select", "Jump or select");
    mapKey(SDL_SCANCODE_RETURN, 112, "Confirm", "Confirm selection");
    mapKey(SDL_SCANCODE_ESCAPE, 113, "Cancel", "Cancel or back");

    // Alternative movement (WASD)
    mapKey(SDL_SCANCODE_W, 100, "Move Up Alt", "Alternative move up");
    mapKey(SDL_SCANCODE_S, 101, "Move Down Alt", "Alternative move down");
    mapKey(SDL_SCANCODE_A, 102, "Move Left Alt", "Alternative move left");
    mapKey(SDL_SCANCODE_D, 103, "Move Right Alt", "Alternative move right");
}

void KeyMapper::createSystemDefaults() {
    // System actions
    mapKey(SDL_SCANCODE_F11, static_cast<ActionId>(SpecialAction::FULLSCREEN),
           "Toggle Fullscreen", "Toggle fullscreen mode");
    mapKey(SDL_SCANCODE_F4, static_cast<ActionId>(SpecialAction::QUIT),
           "Quit (Alt+F4)", "Quit application");
    mapKey(SDL_SCANCODE_PAUSE, static_cast<ActionId>(SpecialAction::PAUSE),
           "Pause", "Pause game");
    mapKey(SDL_SCANCODE_F12, static_cast<ActionId>(SpecialAction::SCREENSHOT),
           "Screenshot", "Take screenshot");
    mapKey(SDL_SCANCODE_TAB, static_cast<ActionId>(SpecialAction::MENU),
           "Menu", "Open game menu");
}

} // namespace framework