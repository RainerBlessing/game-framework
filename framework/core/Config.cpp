#include "Config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <sys/stat.h>

namespace framework {

// ConfigValue implementation
ConfigValue::ConfigValue() : value_("") {
}

ConfigValue::ConfigValue(const std::string& value) : value_(value) {
}

ConfigValue::ConfigValue(int value) : value_(std::to_string(value)) {
}

ConfigValue::ConfigValue(float value) : value_(std::to_string(value)) {
}

ConfigValue::ConfigValue(bool value) : value_(value ? "true" : "false") {
}

std::string ConfigValue::asString(const std::string& defaultValue) const {
    return value_.empty() ? defaultValue : value_;
}

int ConfigValue::asInt(int defaultValue) const {
    if (value_.empty()) return defaultValue;
    try {
        return std::stoi(value_);
    } catch (...) {
        return defaultValue;
    }
}

float ConfigValue::asFloat(float defaultValue) const {
    if (value_.empty()) return defaultValue;
    try {
        return std::stof(value_);
    } catch (...) {
        return defaultValue;
    }
}

bool ConfigValue::asBool(bool defaultValue) const {
    if (value_.empty()) return defaultValue;

    std::string lower = value_;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    if (lower == "true" || lower == "1" || lower == "yes" || lower == "on") {
        return true;
    } else if (lower == "false" || lower == "0" || lower == "no" || lower == "off") {
        return false;
    }

    return defaultValue;
}

bool ConfigValue::isEmpty() const {
    return value_.empty();
}

void ConfigValue::setValue(const std::string& value) {
    value_ = value;
}

// Config implementation
Config::Config() : hotReloadEnabled_(false), lastModified_(0), nextCallbackId_(1) {
}

Config::~Config() {
}

bool Config::load(const std::string& filename, bool merge) {
    configFile_ = resolvePath(filename);

    std::ifstream file(configFile_);
    if (!file.is_open()) {
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    lastModified_ = getFileModificationTime(configFile_);

    return parseINI(buffer.str(), merge);
}

bool Config::save(const std::string& filename) const {
    std::string targetFile = filename.empty() ? configFile_ : resolvePath(filename);

    if (targetFile.empty()) {
        return false;
    }

    std::ofstream file(targetFile);
    if (!file.is_open()) {
        return false;
    }

    file << generateINI();
    return file.good();
}

bool Config::loadFromString(const std::string& content, bool merge) {
    return parseINI(content, merge);
}

std::string Config::toString() const {
    return generateINI();
}

ConfigValue Config::getValue(const std::string& key, const ConfigValue& defaultValue) const {
    auto it = values_.find(key);
    return (it != values_.end()) ? it->second : defaultValue;
}

void Config::setValue(const std::string& key, const ConfigValue& value) {
    auto it = values_.find(key);
    ConfigValue oldValue = (it != values_.end()) ? it->second : ConfigValue();

    values_[key] = value;

    notifyChange(key, oldValue, value);
}

bool Config::hasKey(const std::string& key) const {
    return values_.find(key) != values_.end();
}

bool Config::removeKey(const std::string& key) {
    auto it = values_.find(key);
    if (it != values_.end()) {
        ConfigValue oldValue = it->second;
        values_.erase(it);
        notifyChange(key, oldValue, ConfigValue());
        return true;
    }
    return false;
}

void Config::clear() {
    values_.clear();
}

std::vector<std::string> Config::getKeys() const {
    std::vector<std::string> keys;
    keys.reserve(values_.size());

    for (const auto& pair : values_) {
        keys.push_back(pair.first);
    }

    return keys;
}

std::vector<std::string> Config::getKeysWithPrefix(const std::string& prefix) const {
    std::vector<std::string> keys;

    for (const auto& pair : values_) {
        if (pair.first.length() >= prefix.length() &&
            pair.first.substr(0, prefix.length()) == prefix) {
            keys.push_back(pair.first);
        }
    }

    return keys;
}

void Config::setHotReloadEnabled(bool enable) {
    hotReloadEnabled_ = enable;
}

bool Config::checkForReload() {
    if (!hotReloadEnabled_ || configFile_.empty()) {
        return false;
    }

    long currentModified = getFileModificationTime(configFile_);
    if (currentModified > lastModified_) {
        lastModified_ = currentModified;
        return load(configFile_, false); // Reload completely
    }

    return false;
}

int Config::addChangeCallback(ConfigChangeCallback callback) {
    int id = nextCallbackId_++;
    changeCallbacks_[id] = callback;
    return id;
}

void Config::removeChangeCallback(int callbackId) {
    changeCallbacks_.erase(callbackId);
}

void Config::setBasePath(const std::string& basePath) {
    basePath_ = basePath;

    // Ensure base path ends with separator
    if (!basePath_.empty() && basePath_.back() != '/' && basePath_.back() != '\\') {
        basePath_ += '/';
    }
}

const std::string& Config::getBasePath() const {
    return basePath_;
}

const std::string& Config::getConfigFile() const {
    return configFile_;
}

// Convenience methods
std::string Config::getString(const std::string& key, const std::string& defaultValue) const {
    return getValue(key, ConfigValue(defaultValue)).asString(defaultValue);
}

int Config::getInt(const std::string& key, int defaultValue) const {
    return getValue(key, ConfigValue(defaultValue)).asInt(defaultValue);
}

float Config::getFloat(const std::string& key, float defaultValue) const {
    return getValue(key, ConfigValue(defaultValue)).asFloat(defaultValue);
}

bool Config::getBool(const std::string& key, bool defaultValue) const {
    return getValue(key, ConfigValue(defaultValue)).asBool(defaultValue);
}

void Config::setString(const std::string& key, const std::string& value) {
    setValue(key, ConfigValue(value));
}

void Config::setInt(const std::string& key, int value) {
    setValue(key, ConfigValue(value));
}

void Config::setFloat(const std::string& key, float value) {
    setValue(key, ConfigValue(value));
}

void Config::setBool(const std::string& key, bool value) {
    setValue(key, ConfigValue(value));
}

// Private methods
bool Config::parseINI(const std::string& content, bool merge) {
    if (!merge) {
        values_.clear();
    }

    std::istringstream stream(content);
    std::string line;
    std::string currentSection;

    while (std::getline(stream, line)) {
        line = trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        // Handle sections [section]
        if (line[0] == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.length() - 2);
            if (!currentSection.empty()) {
                currentSection += ".";
            }
            continue;
        }

        // Handle key=value pairs
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = trim(line.substr(0, pos));
            std::string value = trim(line.substr(pos + 1));

            // Remove quotes if present
            if (value.length() >= 2 &&
                ((value.front() == '"' && value.back() == '"') ||
                 (value.front() == '\'' && value.back() == '\''))) {
                value = value.substr(1, value.length() - 2);
            }

            if (!key.empty()) {
                std::string fullKey = currentSection + key;
                values_[fullKey] = ConfigValue(value);
            }
        }
    }

    return true;
}

std::string Config::generateINI() const {
    std::ostringstream oss;
    std::map<std::string, std::map<std::string, std::string>> sections;

    // Group keys by section
    for (const auto& pair : values_) {
        const std::string& key = pair.first;
        const std::string& value = pair.second.asString();

        size_t dotPos = key.find('.');
        if (dotPos != std::string::npos) {
            std::string section = key.substr(0, dotPos);
            std::string subkey = key.substr(dotPos + 1);
            sections[section][subkey] = value;
        } else {
            sections[""][key] = value;
        }
    }

    // Write global section first
    if (sections.find("") != sections.end()) {
        for (const auto& pair : sections[""]) {
            oss << pair.first << "=" << pair.second << "\n";
        }
        sections.erase("");
        if (!sections.empty()) {
            oss << "\n";
        }
    }

    // Write other sections
    for (const auto& section : sections) {
        oss << "[" << section.first << "]\n";
        for (const auto& pair : section.second) {
            oss << pair.first << "=" << pair.second << "\n";
        }
        oss << "\n";
    }

    return oss.str();
}

std::string Config::resolvePath(const std::string& filename) const {
    // If filename is already absolute, return as-is
    if (!filename.empty() && (filename[0] == '/' || (filename.length() > 1 && filename[1] == ':'))) {
        return filename;
    }

    // Combine with base path
    return basePath_ + filename;
}

long Config::getFileModificationTime(const std::string& filename) const {
    struct stat buffer;
    if (stat(filename.c_str(), &buffer) == 0) {
        return buffer.st_mtime;
    }
    return 0;
}

std::string Config::trim(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }

    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

void Config::notifyChange(const std::string& key, const ConfigValue& oldValue, const ConfigValue& newValue) {
    for (const auto& pair : changeCallbacks_) {
        if (pair.second) {
            pair.second(key, oldValue, newValue);
        }
    }
}

// GlobalConfig implementation
Config* GlobalConfig::instance_ = nullptr;
Config GlobalConfig::defaultInstance_;

Config& GlobalConfig::getInstance() {
    return instance_ ? *instance_ : defaultInstance_;
}

void GlobalConfig::setInstance(Config* config) {
    instance_ = config;
}

} // namespace framework