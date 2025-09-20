#include "AssetManager.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sys/stat.h>

namespace framework {

AssetManager::AssetManager(size_t memoryLimit)
    : memoryLimit_(memoryLimit), currentMemoryUsage_(0), basePath_("") {
}

AssetManager::~AssetManager() {
    clearCache();
}

bool AssetManager::preload(const std::string& filename, const AssetLoadConfig& config) {
    // Use loadAsset directly without caching
    AssetLoadConfig preloadConfig = config;
    preloadConfig.cached = true; // Force caching for preload

    auto asset = loadAsset(resolvePath(filename), preloadConfig);
    return asset != nullptr;
}

void AssetManager::unload(const std::string& filename) {
    std::lock_guard<std::mutex> lock(cacheMutex_);

    std::string fullPath = resolvePath(filename);
    auto it = cache_.find(fullPath);

    if (it != cache_.end()) {
        currentMemoryUsage_ -= it->second.size;
        cache_.erase(it);
    }
}

void AssetManager::clearCache() {
    std::lock_guard<std::mutex> lock(cacheMutex_);
    cache_.clear();
    currentMemoryUsage_ = 0;
}

size_t AssetManager::getMemoryUsage() const {
    std::lock_guard<std::mutex> lock(cacheMutex_);
    return currentMemoryUsage_;
}

size_t AssetManager::getMemoryLimit() const {
    return memoryLimit_;
}

void AssetManager::setMemoryLimit(size_t limit) {
    std::lock_guard<std::mutex> lock(cacheMutex_);
    memoryLimit_ = limit;
    enforceMemoryLimit();
}

void AssetManager::setBasePath(const std::string& basePath) {
    basePath_ = basePath;

    // Ensure base path ends with separator
    if (!basePath_.empty() && basePath_.back() != '/' && basePath_.back() != '\\') {
        basePath_ += '/';
    }
}

const std::string& AssetManager::getBasePath() const {
    return basePath_;
}

bool AssetManager::isCached(const std::string& filename) const {
    std::lock_guard<std::mutex> lock(cacheMutex_);
    std::string fullPath = resolvePath(filename);
    return cache_.find(fullPath) != cache_.end();
}

std::vector<std::tuple<std::string, size_t, int>> AssetManager::getCacheStats() const {
    std::lock_guard<std::mutex> lock(cacheMutex_);

    std::vector<std::tuple<std::string, size_t, int>> stats;
    stats.reserve(cache_.size());

    for (const auto& pair : cache_) {
        const CacheEntry& entry = pair.second;
        stats.emplace_back(entry.filename, entry.size, entry.refCount);
    }

    return stats;
}

std::string AssetManager::resolvePath(const std::string& filename) const {
    // If filename is already absolute, return as-is
    if (!filename.empty() && (filename[0] == '/' || (filename.length() > 1 && filename[1] == ':'))) {
        return filename;
    }

    // Combine with base path
    return basePath_ + filename;
}

void* AssetManager::findLoader(const std::string& filename) const {
    // Extract file extension for loader matching
    size_t dotPos = filename.find_last_of('.');
    if (dotPos == std::string::npos) {
        return nullptr;
    }

    std::string extension = filename.substr(dotPos + 1);
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

    // Look for loader by extension
    auto it = loaders_.find(extension);
    if (it != loaders_.end()) {
        return it->second.get();
    }

    return nullptr;
}

void AssetManager::enforceMemoryLimit() {
    if (memoryLimit_ == 0 || currentMemoryUsage_ <= memoryLimit_) {
        return;
    }

    // Create list of eviction candidates (assets with refCount == 0)
    std::vector<std::pair<std::string, std::chrono::steady_clock::time_point>> candidates;

    for (const auto& pair : cache_) {
        const CacheEntry& entry = pair.second;
        if (entry.refCount == 0) {
            candidates.emplace_back(pair.first, entry.lastAccess);
        }
    }

    // Sort by last access time (oldest first)
    std::sort(candidates.begin(), candidates.end(),
        [](const std::pair<std::string, std::chrono::steady_clock::time_point>& a,
           const std::pair<std::string, std::chrono::steady_clock::time_point>& b) {
            return a.second < b.second;
        });

    // Remove oldest assets until under memory limit
    for (const auto& candidate : candidates) {
        if (currentMemoryUsage_ <= memoryLimit_) {
            break;
        }

        auto it = cache_.find(candidate.first);
        if (it != cache_.end()) {
            currentMemoryUsage_ -= it->second.size;
            cache_.erase(it);
        }
    }
}

std::shared_ptr<Asset> AssetManager::loadAsset(const std::string& filename, const AssetLoadConfig& config) {
    // Find appropriate loader
    void* loader = findLoader(filename);
    if (!loader) {
        std::cerr << "AssetManager: No loader found for file: " << filename << std::endl;
        return nullptr;
    }

    // Check if file exists (C++11 compatible)
    struct stat buffer;
    if (stat(filename.c_str(), &buffer) != 0) {
        std::cerr << "AssetManager: File not found: " << filename << std::endl;
        return nullptr;
    }

    // For now, return nullptr since we don't have concrete loaders implemented yet
    // This will be filled in when specific asset loaders are implemented
    std::cerr << "AssetManager: Asset loading not yet implemented for: " << filename << std::endl;
    return nullptr;
}

} // namespace framework