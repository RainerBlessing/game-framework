#ifndef FRAMEWORK_ASSETS_ASSETMANAGER_H
#define FRAMEWORK_ASSETS_ASSETMANAGER_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <mutex>
#include <future>
#include <chrono>

namespace framework {

/**
 * @brief Base class for all assets managed by AssetManager
 */
class Asset {
public:
    virtual ~Asset() = default;

    /**
     * @brief Get asset size in bytes
     * @return Size in bytes
     */
    virtual size_t getSize() const = 0;

    /**
     * @brief Check if asset is loaded
     * @return true if loaded
     */
    virtual bool isLoaded() const = 0;

    /**
     * @brief Get asset type identifier
     * @return Type string
     */
    virtual std::string getType() const = 0;
};

/**
 * @brief Asset reference handle with automatic reference counting
 */
template<typename T>
class AssetRef {
public:
    AssetRef() : asset_(nullptr), refCount_(nullptr) {}

    explicit AssetRef(std::shared_ptr<T> asset)
        : asset_(asset), refCount_(asset ? new int(1) : nullptr) {}

    AssetRef(const AssetRef& other)
        : asset_(other.asset_), refCount_(other.refCount_) {
        if (refCount_) {
            (*refCount_)++;
        }
    }

    AssetRef& operator=(const AssetRef& other) {
        if (this != &other) {
            release();
            asset_ = other.asset_;
            refCount_ = other.refCount_;
            if (refCount_) {
                (*refCount_)++;
            }
        }
        return *this;
    }

    ~AssetRef() {
        release();
    }

    T* get() const { return asset_.get(); }
    T& operator*() const { return *asset_; }
    T* operator->() const { return asset_.get(); }

    bool isValid() const { return asset_ != nullptr; }
    int getRefCount() const { return refCount_ ? *refCount_ : 0; }

private:
    void release() {
        if (refCount_) {
            (*refCount_)--;
            if (*refCount_ <= 0) {
                delete refCount_;
                asset_.reset();
            }
            refCount_ = nullptr;
        }
    }

    std::shared_ptr<T> asset_;
    int* refCount_;
};

/**
 * @brief Asset loading configuration
 */
struct AssetLoadConfig {
    bool async;                    // Load asynchronously
    bool cached;                   // Keep in cache after loading
    size_t priority;               // Loading priority (0 = highest)
    std::string basePath;          // Base path for relative files

    AssetLoadConfig()
        : async(false), cached(true), priority(100), basePath("") {}
};

/**
 * @brief Asset loader interface
 */
template<typename T>
class AssetLoader {
public:
    virtual ~AssetLoader() = default;

    /**
     * @brief Load asset from file
     * @param filename Asset filename
     * @param config Loading configuration
     * @return Loaded asset or nullptr on failure
     */
    virtual std::shared_ptr<T> load(const std::string& filename, const AssetLoadConfig& config) = 0;

    /**
     * @brief Check if loader supports file type
     * @param filename Asset filename
     * @return true if supported
     */
    virtual bool supports(const std::string& filename) const = 0;

    /**
     * @brief Get loader type identifier
     * @return Type string
     */
    virtual std::string getType() const = 0;
};

/**
 * @brief Generic asset manager with caching and reference counting
 *
 * Provides centralized asset loading, caching, and memory management.
 * Supports async loading, reference counting, and memory limits.
 * Thread-safe for concurrent access.
 */
class AssetManager {
public:
    /**
     * @brief Constructor
     * @param memoryLimit Maximum memory usage in bytes (0 = unlimited)
     */
    explicit AssetManager(size_t memoryLimit = 0);

    /**
     * @brief Destructor
     */
    ~AssetManager();

    /**
     * @brief Load asset synchronously
     * @param filename Asset filename
     * @param config Loading configuration
     * @return Asset reference
     */
    template<typename T>
    AssetRef<T> load(const std::string& filename, const AssetLoadConfig& config = AssetLoadConfig());

    /**
     * @brief Load asset asynchronously
     * @param filename Asset filename
     * @param config Loading configuration
     * @return Future for asset reference
     */
    template<typename T>
    std::future<AssetRef<T>> loadAsync(const std::string& filename, const AssetLoadConfig& config = AssetLoadConfig());

    /**
     * @brief Preload asset into cache
     * @param filename Asset filename
     * @param config Loading configuration
     * @return true if successful
     */
    bool preload(const std::string& filename, const AssetLoadConfig& config = AssetLoadConfig());

    /**
     * @brief Register asset loader
     * @param loader Asset loader instance
     */
    template<typename T>
    void registerLoader(std::unique_ptr<AssetLoader<T>> loader);

    /**
     * @brief Unload specific asset from cache
     * @param filename Asset filename
     */
    void unload(const std::string& filename);

    /**
     * @brief Clear all cached assets
     */
    void clearCache();

    /**
     * @brief Get current memory usage
     * @return Memory usage in bytes
     */
    size_t getMemoryUsage() const;

    /**
     * @brief Get memory limit
     * @return Memory limit in bytes (0 = unlimited)
     */
    size_t getMemoryLimit() const;

    /**
     * @brief Set memory limit
     * @param limit Memory limit in bytes (0 = unlimited)
     */
    void setMemoryLimit(size_t limit);

    /**
     * @brief Set base path for relative filenames
     * @param basePath Base directory path
     */
    void setBasePath(const std::string& basePath);

    /**
     * @brief Get base path
     * @return Base directory path
     */
    const std::string& getBasePath() const;

    /**
     * @brief Check if asset is cached
     * @param filename Asset filename
     * @return true if cached
     */
    bool isCached(const std::string& filename) const;

    /**
     * @brief Get asset cache statistics
     * @return Vector of asset info (filename, size, refcount)
     */
    std::vector<std::tuple<std::string, size_t, int>> getCacheStats() const;

private:
    struct CacheEntry {
        std::shared_ptr<Asset> asset;
        std::string filename;
        size_t size;
        int refCount;
        std::chrono::steady_clock::time_point lastAccess;

        CacheEntry(std::shared_ptr<Asset> a, const std::string& f)
            : asset(a), filename(f), size(a ? a->getSize() : 0), refCount(1),
              lastAccess(std::chrono::steady_clock::now()) {}
    };

    mutable std::mutex cacheMutex_;
    std::unordered_map<std::string, CacheEntry> cache_;
    std::unordered_map<std::string, std::unique_ptr<void, void(*)(void*)>> loaders_;

    size_t memoryLimit_;
    size_t currentMemoryUsage_;
    std::string basePath_;

    /**
     * @brief Resolve full path for filename
     * @param filename Relative or absolute filename
     * @return Full resolved path
     */
    std::string resolvePath(const std::string& filename) const;

    /**
     * @brief Find loader for file type
     * @param filename Asset filename
     * @return Loader pointer or nullptr
     */
    void* findLoader(const std::string& filename) const;

    /**
     * @brief Enforce memory limit by evicting assets
     */
    void enforceMemoryLimit();

    /**
     * @brief Load asset using appropriate loader
     * @param filename Asset filename
     * @param config Loading configuration
     * @return Loaded asset or nullptr
     */
    std::shared_ptr<Asset> loadAsset(const std::string& filename, const AssetLoadConfig& config);
};

// Template implementations
template<typename T>
AssetRef<T> AssetManager::load(const std::string& filename, const AssetLoadConfig& config) {
    std::lock_guard<std::mutex> lock(cacheMutex_);

    std::string fullPath = resolvePath(filename);

    // Check cache first
    auto it = cache_.find(fullPath);
    if (it != cache_.end()) {
        it->second.refCount++;
        it->second.lastAccess = std::chrono::steady_clock::now();
        auto typedAsset = std::dynamic_pointer_cast<T>(it->second.asset);
        if (typedAsset) {
            return AssetRef<T>(typedAsset);
        }
    }

    // Load new asset
    auto asset = loadAsset(fullPath, config);
    if (!asset) {
        return AssetRef<T>();
    }

    auto typedAsset = std::dynamic_pointer_cast<T>(asset);
    if (!typedAsset) {
        return AssetRef<T>();
    }

    // Add to cache if requested
    if (config.cached) {
        cache_.emplace(fullPath, CacheEntry(asset, fullPath));
        currentMemoryUsage_ += asset->getSize();
        enforceMemoryLimit();
    }

    return AssetRef<T>(typedAsset);
}

template<typename T>
std::future<AssetRef<T>> AssetManager::loadAsync(const std::string& filename, const AssetLoadConfig& config) {
    return std::async(std::launch::async, [this, filename, config]() {
        return load<T>(filename, config);
    });
}

template<typename T>
void AssetManager::registerLoader(std::unique_ptr<AssetLoader<T>> loader) {
    std::string type = loader->getType();
    auto deleter = [](void* ptr) {
        delete static_cast<AssetLoader<T>*>(ptr);
    };
    loaders_[type] = std::unique_ptr<void, void(*)(void*)>(loader.release(), deleter);
}

} // namespace framework

#endif // FRAMEWORK_ASSETS_ASSETMANAGER_H