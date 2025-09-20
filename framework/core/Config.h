#ifndef FRAMEWORK_CORE_CONFIG_H
#define FRAMEWORK_CORE_CONFIG_H

#include <string>
#include <map>
#include <vector>
#include <functional>

namespace framework {

/**
 * @brief Configuration value container with type conversions
 */
class ConfigValue {
public:
    /**
     * @brief Default constructor (empty value)
     */
    ConfigValue();

    /**
     * @brief String constructor
     * @param value String value
     */
    explicit ConfigValue(const std::string& value);

    /**
     * @brief Integer constructor
     * @param value Integer value
     */
    explicit ConfigValue(int value);

    /**
     * @brief Float constructor
     * @param value Float value
     */
    explicit ConfigValue(float value);

    /**
     * @brief Boolean constructor
     * @param value Boolean value
     */
    explicit ConfigValue(bool value);

    /**
     * @brief Get string value
     * @param defaultValue Default if conversion fails
     * @return String value
     */
    std::string asString(const std::string& defaultValue = "") const;

    /**
     * @brief Get integer value
     * @param defaultValue Default if conversion fails
     * @return Integer value
     */
    int asInt(int defaultValue = 0) const;

    /**
     * @brief Get float value
     * @param defaultValue Default if conversion fails
     * @return Float value
     */
    float asFloat(float defaultValue = 0.0f) const;

    /**
     * @brief Get boolean value
     * @param defaultValue Default if conversion fails
     * @return Boolean value
     */
    bool asBool(bool defaultValue = false) const;

    /**
     * @brief Check if value is empty
     * @return true if empty
     */
    bool isEmpty() const;

    /**
     * @brief Set value from string
     * @param value String representation
     */
    void setValue(const std::string& value);

private:
    std::string value_;
};

/**
 * @brief Configuration change callback
 * @param key Configuration key that changed
 * @param oldValue Previous value
 * @param newValue New value
 */
using ConfigChangeCallback = std::function<void(const std::string& key,
                                               const ConfigValue& oldValue,
                                               const ConfigValue& newValue)>;

/**
 * @brief Configuration management system
 *
 * Provides flexible configuration loading, saving, and management.
 * Supports INI-style key=value format with sections and comments.
 * Supports hot-reloading and change notifications.
 */
class Config {
public:
    /**
     * @brief Constructor
     */
    Config();

    /**
     * @brief Destructor
     */
    ~Config();

    /**
     * @brief Load configuration from file
     * @param filename Configuration file path
     * @param merge If true, merge with existing config
     * @return true if successful
     */
    bool load(const std::string& filename, bool merge = false);

    /**
     * @brief Save configuration to file
     * @param filename Configuration file path (empty = current file)
     * @return true if successful
     */
    bool save(const std::string& filename = "") const;

    /**
     * @brief Load configuration from string
     * @param content Configuration content
     * @param merge If true, merge with existing config
     * @return true if successful
     */
    bool loadFromString(const std::string& content, bool merge = false);

    /**
     * @brief Export configuration to string
     * @return Configuration content
     */
    std::string toString() const;

    /**
     * @brief Get configuration value
     * @param key Configuration key
     * @param defaultValue Default value if key not found
     * @return Configuration value
     */
    ConfigValue getValue(const std::string& key, const ConfigValue& defaultValue = ConfigValue()) const;

    /**
     * @brief Set configuration value
     * @param key Configuration key
     * @param value Configuration value
     */
    void setValue(const std::string& key, const ConfigValue& value);

    /**
     * @brief Check if key exists
     * @param key Configuration key
     * @return true if exists
     */
    bool hasKey(const std::string& key) const;

    /**
     * @brief Remove configuration key
     * @param key Configuration key
     * @return true if key existed
     */
    bool removeKey(const std::string& key);

    /**
     * @brief Clear all configuration
     */
    void clear();

    /**
     * @brief Get all keys
     * @return Vector of all configuration keys
     */
    std::vector<std::string> getKeys() const;

    /**
     * @brief Get keys with prefix
     * @param prefix Key prefix
     * @return Vector of matching keys
     */
    std::vector<std::string> getKeysWithPrefix(const std::string& prefix) const;

    /**
     * @brief Enable hot-reloading
     * @param enable Enable or disable hot-reloading
     */
    void setHotReloadEnabled(bool enable);

    /**
     * @brief Check for file changes and reload if needed
     * @return true if file was reloaded
     */
    bool checkForReload();

    /**
     * @brief Add change callback
     * @param callback Callback function
     * @return Callback ID for removal
     */
    int addChangeCallback(ConfigChangeCallback callback);

    /**
     * @brief Remove change callback
     * @param callbackId Callback ID from addChangeCallback
     */
    void removeChangeCallback(int callbackId);

    /**
     * @brief Set base path for relative includes
     * @param basePath Base directory path
     */
    void setBasePath(const std::string& basePath);

    /**
     * @brief Get base path
     * @return Base directory path
     */
    const std::string& getBasePath() const;

    /**
     * @brief Get current configuration file
     * @return Configuration file path
     */
    const std::string& getConfigFile() const;

    // Convenience methods for common types
    /**
     * @brief Get string value
     * @param key Configuration key
     * @param defaultValue Default value
     * @return String value
     */
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;

    /**
     * @brief Get integer value
     * @param key Configuration key
     * @param defaultValue Default value
     * @return Integer value
     */
    int getInt(const std::string& key, int defaultValue = 0) const;

    /**
     * @brief Get float value
     * @param key Configuration key
     * @param defaultValue Default value
     * @return Float value
     */
    float getFloat(const std::string& key, float defaultValue = 0.0f) const;

    /**
     * @brief Get boolean value
     * @param key Configuration key
     * @param defaultValue Default value
     * @return Boolean value
     */
    bool getBool(const std::string& key, bool defaultValue = false) const;

    /**
     * @brief Set string value
     * @param key Configuration key
     * @param value String value
     */
    void setString(const std::string& key, const std::string& value);

    /**
     * @brief Set integer value
     * @param key Configuration key
     * @param value Integer value
     */
    void setInt(const std::string& key, int value);

    /**
     * @brief Set float value
     * @param key Configuration key
     * @param value Float value
     */
    void setFloat(const std::string& key, float value);

    /**
     * @brief Set boolean value
     * @param key Configuration key
     * @param value Boolean value
     */
    void setBool(const std::string& key, bool value);

private:
    std::map<std::string, ConfigValue> values_;
    std::map<int, ConfigChangeCallback> changeCallbacks_;
    std::string configFile_;
    std::string basePath_;
    bool hotReloadEnabled_;
    long lastModified_;
    int nextCallbackId_;

    /**
     * @brief Parse INI-style configuration content
     * @param content Configuration text
     * @param merge Merge with existing values
     * @return true if successful
     */
    bool parseINI(const std::string& content, bool merge);

    /**
     * @brief Generate INI-style configuration content
     * @return Configuration text
     */
    std::string generateINI() const;

    /**
     * @brief Resolve full path for filename
     * @param filename Relative or absolute filename
     * @return Full resolved path
     */
    std::string resolvePath(const std::string& filename) const;

    /**
     * @brief Get file modification time
     * @param filename File path
     * @return Modification time or 0 if error
     */
    long getFileModificationTime(const std::string& filename) const;

    /**
     * @brief Trim whitespace from string
     * @param str Input string
     * @return Trimmed string
     */
    std::string trim(const std::string& str) const;

    /**
     * @brief Notify change callbacks
     * @param key Changed key
     * @param oldValue Previous value
     * @param newValue New value
     */
    void notifyChange(const std::string& key, const ConfigValue& oldValue, const ConfigValue& newValue);
};

/**
 * @brief Global configuration instance
 *
 * Provides a singleton-like access to application configuration.
 * Can be replaced with custom instance if needed.
 */
class GlobalConfig {
public:
    /**
     * @brief Get global configuration instance
     * @return Configuration reference
     */
    static Config& getInstance();

    /**
     * @brief Set global configuration instance
     * @param config Custom configuration instance
     */
    static void setInstance(Config* config);

private:
    static Config* instance_;
    static Config defaultInstance_;
};

} // namespace framework

#endif // FRAMEWORK_CORE_CONFIG_H