#ifndef FRAMEWORK_INPUT_KEYMAPPER_H
#define FRAMEWORK_INPUT_KEYMAPPER_H

#include <map>
#include <string>
#include <vector>
#include <SDL.h>

namespace framework {

/**
 * @brief Action identifier type
 */
using ActionId = int;

/**
 * @brief Special action IDs
 */
enum class SpecialAction : ActionId {
    NONE = 0,
    QUIT = 1,
    PAUSE = 2,
    FULLSCREEN = 3,
    SCREENSHOT = 4,
    MENU = 5
};

/**
 * @brief Key mapping configuration entry
 */
struct KeyMapping {
    int scancode;           // SDL scancode
    ActionId action;        // Action identifier
    std::string name;       // Human-readable name
    std::string description; // Action description

    KeyMapping(int sc = 0, ActionId act = 0, const std::string& n = "", const std::string& desc = "")
        : scancode(sc), action(act), name(n), description(desc) {}
};

/**
 * @brief Configurable key mapping system
 *
 * Maps physical keys to logical actions. Supports loading/saving configurations
 * and runtime remapping.
 */
class KeyMapper {
public:
    /**
     * @brief Constructor
     */
    KeyMapper();

    /**
     * @brief Destructor
     */
    ~KeyMapper() = default;

    /**
     * @brief Initialize with default mappings
     */
    void initializeDefaults();

    /**
     * @brief Map a key to an action
     * @param scancode SDL scancode
     * @param action Action identifier
     * @param name Action name
     * @param description Action description
     */
    void mapKey(int scancode, ActionId action, const std::string& name = "",
                const std::string& description = "");

    /**
     * @brief Remove key mapping
     * @param scancode SDL scancode
     */
    void unmapKey(int scancode);

    /**
     * @brief Get action for a key
     * @param scancode SDL scancode
     * @return Action ID or 0 if not mapped
     */
    ActionId getAction(int scancode) const;

    /**
     * @brief Get key mapping info
     * @param scancode SDL scancode
     * @return Pointer to mapping or nullptr if not found
     */
    const KeyMapping* getMapping(int scancode) const;

    /**
     * @brief Get all mappings
     * @return Vector of all key mappings
     */
    std::vector<KeyMapping> getAllMappings() const;

    /**
     * @brief Find key for action
     * @param action Action identifier
     * @return SDL scancode or -1 if not found
     */
    int getKeyForAction(ActionId action) const;

    /**
     * @brief Check if key is mapped
     * @param scancode SDL scancode
     * @return true if key has a mapping
     */
    bool isMapped(int scancode) const;

    /**
     * @brief Check if action is mapped
     * @param action Action identifier
     * @return true if action has a key assigned
     */
    bool isActionMapped(ActionId action) const;

    /**
     * @brief Clear all mappings
     */
    void clear();

    /**
     * @brief Load mappings from file
     * @param filename Configuration file path
     * @return true if successful
     */
    bool loadFromFile(const std::string& filename);

    /**
     * @brief Save mappings to file
     * @param filename Configuration file path
     * @return true if successful
     */
    bool saveToFile(const std::string& filename) const;

    /**
     * @brief Load mappings from string (JSON format)
     * @param configString JSON configuration string
     * @return true if successful
     */
    bool loadFromString(const std::string& configString);

    /**
     * @brief Save mappings to string (JSON format)
     * @return JSON configuration string
     */
    std::string saveToString() const;

    /**
     * @brief Get SDL scancode name
     * @param scancode SDL scancode
     * @return Human-readable key name
     */
    static std::string getKeyName(int scancode);

    /**
     * @brief Get SDL scancode from name
     * @param keyName Human-readable key name
     * @return SDL scancode or -1 if not found
     */
    static int getScancodeFromName(const std::string& keyName);

    /**
     * @brief Check for mapping conflicts
     * @param scancode SDL scancode to check
     * @param action New action to assign
     * @return Conflicting action ID or 0 if no conflict
     */
    ActionId checkConflict(int scancode, ActionId action) const;

    /**
     * @brief Resolve mapping conflict by reassigning
     * @param scancode SDL scancode
     * @param newAction New action
     * @param reassignConflict If true, reassign conflicting action to different key
     * @return true if successful
     */
    bool resolveConflict(int scancode, ActionId newAction, bool reassignConflict = false);

private:
    std::map<int, KeyMapping> keyMappings_;     // scancode -> mapping
    std::map<ActionId, int> actionToKey_;       // action -> scancode

    /**
     * @brief Update reverse mapping
     */
    void updateReverseMappings();

    /**
     * @brief Create default game mappings
     */
    void createGameDefaults();

    /**
     * @brief Create default system mappings
     */
    void createSystemDefaults();
};

} // namespace framework

#endif // FRAMEWORK_INPUT_KEYMAPPER_H