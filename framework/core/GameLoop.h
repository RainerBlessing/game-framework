#ifndef FRAMEWORK_CORE_GAMELOOP_H
#define FRAMEWORK_CORE_GAMELOOP_H

#include "IGame.h"
#include <chrono>
#include <functional>

namespace framework {

/**
 * @brief Performance statistics for the game loop
 */
struct PerformanceStats {
    float currentFPS;           // Current frames per second
    float averageFPS;           // Average FPS over time window
    float minFPS;               // Minimum FPS in current window
    float maxFPS;               // Maximum FPS in current window
    float frameTimeMs;          // Last frame time in milliseconds
    float averageFrameTimeMs;   // Average frame time in milliseconds
    float updateTimeMs;         // Time spent in update phase
    float renderTimeMs;         // Time spent in render phase
    int totalFrames;            // Total frames rendered
    int skippedFrames;          // Frames skipped due to lag

    PerformanceStats() : currentFPS(0.0f), averageFPS(0.0f), minFPS(0.0f), maxFPS(0.0f),
                        frameTimeMs(0.0f), averageFrameTimeMs(0.0f), updateTimeMs(0.0f),
                        renderTimeMs(0.0f), totalFrames(0), skippedFrames(0) {}
};

/**
 * @brief Game loop configuration
 */
struct GameLoopConfig {
    int targetFPS;              // Target frames per second
    int maxFrameSkip;           // Maximum frames to skip when lagging
    bool vsyncEnabled;          // Enable VSync if available
    bool unlimitedFPS;          // Disable FPS limiting
    float timeScale;            // Time scale multiplier for game speed
    bool pauseOnFocusLoss;      // Pause when window loses focus

    GameLoopConfig()
        : targetFPS(60), maxFrameSkip(5), vsyncEnabled(true),
          unlimitedFPS(false), timeScale(1.0f), pauseOnFocusLoss(true) {}
};

/**
 * @brief Game loop event callback types
 */
using LoopUpdateCallback = std::function<void(float deltaTime)>;
using LoopRenderCallback = std::function<void(float interpolation)>;
using LoopFocusCallback = std::function<void(bool hasFocus)>;

/**
 * @brief High-precision game loop with fixed timestep and interpolation
 *
 * Provides a consistent, frame-rate independent game loop that separates
 * update logic from rendering. Supports configurable FPS limiting,
 * performance monitoring, and smooth interpolation for rendering.
 */
class GameLoop {
public:
    /**
     * @brief Constructor
     */
    GameLoop();

    /**
     * @brief Destructor
     */
    ~GameLoop();

    /**
     * @brief Initialize the game loop
     * @param config Loop configuration
     * @return true if successful
     */
    bool initialize(const GameLoopConfig& config = GameLoopConfig());

    /**
     * @brief Shutdown the game loop
     */
    void shutdown();

    /**
     * @brief Set the game instance to run
     * @param game Game instance (does not take ownership)
     */
    void setGame(IGame* game);

    /**
     * @brief Run the main game loop
     * @return Exit code (0 for success)
     */
    int run();

    /**
     * @brief Request loop termination
     */
    void quit();

    /**
     * @brief Check if loop is running
     * @return true if running
     */
    bool isRunning() const;

    /**
     * @brief Pause the game loop
     */
    void pause();

    /**
     * @brief Resume the game loop
     */
    void resume();

    /**
     * @brief Check if loop is paused
     * @return true if paused
     */
    bool isPaused() const;

    /**
     * @brief Set target FPS
     * @param fps Target frames per second
     */
    void setTargetFPS(int fps);

    /**
     * @brief Get target FPS
     * @return Target frames per second
     */
    int getTargetFPS() const;

    /**
     * @brief Set time scale
     * @param scale Time scale multiplier (1.0 = normal speed)
     */
    void setTimeScale(float scale);

    /**
     * @brief Get time scale
     * @return Current time scale
     */
    float getTimeScale() const;

    /**
     * @brief Get performance statistics
     * @return Current performance stats
     */
    const PerformanceStats& getPerformanceStats() const;

    /**
     * @brief Reset performance statistics
     */
    void resetPerformanceStats();

    /**
     * @brief Set update callback (alternative to IGame)
     * @param callback Function to call for updates
     */
    void setUpdateCallback(LoopUpdateCallback callback);

    /**
     * @brief Set render callback (alternative to IGame)
     * @param callback Function to call for rendering
     */
    void setRenderCallback(LoopRenderCallback callback);

    /**
     * @brief Set focus change callback
     * @param callback Function to call when focus changes
     */
    void setFocusCallback(LoopFocusCallback callback);

    /**
     * @brief Single step execution (for debugging)
     * @param deltaTime Fixed delta time for the step
     */
    void step(float deltaTime = 0.016f);

    /**
     * @brief Enable/disable frame skipping
     * @param enabled Whether to allow frame skipping
     * @param maxSkip Maximum frames to skip
     */
    void setFrameSkipping(bool enabled, int maxSkip = 5);

    /**
     * @brief Get current delta time
     * @return Delta time in seconds
     */
    float getDeltaTime() const;

    /**
     * @brief Get interpolation factor for rendering
     * @return Interpolation value (0.0 - 1.0)
     */
    float getInterpolation() const;

private:
    // High-precision timing
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = Clock::duration;

    IGame* game_;
    GameLoopConfig config_;
    PerformanceStats stats_;

    bool initialized_;
    bool running_;
    bool paused_;
    bool hasFocus_;

    // Timing variables
    TimePoint startTime_;
    TimePoint lastUpdateTime_;
    TimePoint lastFrameTime_;
    float fixedDeltaTime_;
    float accumulator_;
    float currentDeltaTime_;
    float interpolation_;

    // Performance tracking
    static const int FPS_SAMPLE_COUNT = 60;
    float fpsSamples_[FPS_SAMPLE_COUNT];
    int fpsSampleIndex_;
    TimePoint lastStatsUpdate_;

    // Callback functions
    LoopUpdateCallback updateCallback_;
    LoopRenderCallback renderCallback_;
    LoopFocusCallback focusCallback_;

    /**
     * @brief Convert duration to seconds
     * @param duration Duration to convert
     * @return Time in seconds
     */
    float durationToSeconds(const Duration& duration) const;

    /**
     * @brief Update timing calculations
     * @param currentTime Current time point
     */
    void updateTiming(const TimePoint& currentTime);

    /**
     * @brief Update performance statistics
     * @param frameTime Frame time in seconds
     */
    void updateStats(float frameTime);

    /**
     * @brief Perform game update with fixed timestep
     * @param deltaTime Fixed delta time
     */
    void performUpdate(float deltaTime);

    /**
     * @brief Perform game rendering with interpolation
     * @param interpolation Interpolation factor
     */
    void performRender(float interpolation);

    /**
     * @brief Handle focus change
     * @param hasFocus Whether window has focus
     */
    void handleFocusChange(bool hasFocus);

    /**
     * @brief Limit frame rate if needed
     * @param frameStart Start time of frame
     */
    void limitFrameRate(const TimePoint& frameStart);

    /**
     * @brief Check if frame should be skipped
     * @return true if frame should be skipped
     */
    bool shouldSkipFrame() const;
};

} // namespace framework

#endif // FRAMEWORK_CORE_GAMELOOP_H