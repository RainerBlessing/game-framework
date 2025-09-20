#include "GameLoop.h"
#include <thread>
#include <algorithm>
#include <cmath>

namespace framework {

GameLoop::GameLoop()
    : game_(nullptr), initialized_(false), running_(false), paused_(false),
      hasFocus_(true), fixedDeltaTime_(1.0f / 60.0f), accumulator_(0.0f),
      currentDeltaTime_(0.0f), interpolation_(0.0f), fpsSampleIndex_(0) {

    // Initialize FPS samples
    std::fill(fpsSamples_, fpsSamples_ + FPS_SAMPLE_COUNT, 60.0f);
}

GameLoop::~GameLoop() {
    shutdown();
}

bool GameLoop::initialize(const GameLoopConfig& config) {
    if (initialized_) {
        return true;
    }

    config_ = config;
    fixedDeltaTime_ = 1.0f / config_.targetFPS;

    resetPerformanceStats();

    startTime_ = Clock::now();
    lastUpdateTime_ = startTime_;
    lastFrameTime_ = startTime_;
    lastStatsUpdate_ = startTime_;

    initialized_ = true;
    return true;
}

void GameLoop::shutdown() {
    if (!initialized_) {
        return;
    }

    running_ = false;
    game_ = nullptr;

    updateCallback_ = nullptr;
    renderCallback_ = nullptr;
    focusCallback_ = nullptr;

    initialized_ = false;
}

void GameLoop::setGame(IGame* game) {
    game_ = game;
}

int GameLoop::run() {
    if (!initialized_) {
        return -1;
    }

    running_ = true;
    TimePoint currentTime;
    float frameTime;

    try {
        while (running_) {
            currentTime = Clock::now();

            // Update timing calculations
            updateTiming(currentTime);

            // Handle pausing
            if (paused_ || (!hasFocus_ && config_.pauseOnFocusLoss)) {
                // Sleep to avoid consuming CPU while paused
                std::this_thread::sleep_for(std::chrono::milliseconds(16));
                lastUpdateTime_ = currentTime;
                continue;
            }

            // Fixed timestep update loop
            int frameSkips = 0;
            while (accumulator_ >= fixedDeltaTime_ && frameSkips < config_.maxFrameSkip) {
                float scaledDeltaTime = fixedDeltaTime_ * config_.timeScale;

                auto updateStart = Clock::now();
                performUpdate(scaledDeltaTime);
                auto updateEnd = Clock::now();

                stats_.updateTimeMs = durationToSeconds(updateEnd - updateStart) * 1000.0f;

                accumulator_ -= fixedDeltaTime_;
                frameSkips++;
            }

            // Skip rendering if we're lagging too much
            if (shouldSkipFrame()) {
                stats_.skippedFrames++;
                continue;
            }

            // Calculate interpolation for smooth rendering
            interpolation_ = accumulator_ / fixedDeltaTime_;

            // Render frame
            auto renderStart = Clock::now();
            performRender(interpolation_);
            auto renderEnd = Clock::now();

            stats_.renderTimeMs = durationToSeconds(renderEnd - renderStart) * 1000.0f;

            // Calculate frame time and update statistics
            frameTime = durationToSeconds(currentTime - lastFrameTime_);
            updateStats(frameTime);
            lastFrameTime_ = currentTime;

            // Limit frame rate if needed
            if (!config_.unlimitedFPS && !config_.vsyncEnabled) {
                limitFrameRate(currentTime);
            }

            stats_.totalFrames++;
        }
    } catch (const std::exception& e) {
        // Log error if logging system is available
        return -1;
    } catch (...) {
        return -2;
    }

    return 0;
}

void GameLoop::quit() {
    running_ = false;
}

bool GameLoop::isRunning() const {
    return running_;
}

void GameLoop::pause() {
    paused_ = true;
}

void GameLoop::resume() {
    paused_ = false;

    // Reset timing to avoid large accumulator values
    TimePoint currentTime = Clock::now();
    lastUpdateTime_ = currentTime;
    lastFrameTime_ = currentTime;
    accumulator_ = 0.0f;
}

bool GameLoop::isPaused() const {
    return paused_;
}

void GameLoop::setTargetFPS(int fps) {
    if (fps > 0) {
        config_.targetFPS = fps;
        fixedDeltaTime_ = 1.0f / fps;
    }
}

int GameLoop::getTargetFPS() const {
    return config_.targetFPS;
}

void GameLoop::setTimeScale(float scale) {
    config_.timeScale = std::max(0.0f, scale);
}

float GameLoop::getTimeScale() const {
    return config_.timeScale;
}

const PerformanceStats& GameLoop::getPerformanceStats() const {
    return stats_;
}

void GameLoop::resetPerformanceStats() {
    stats_ = PerformanceStats();
    stats_.minFPS = static_cast<float>(config_.targetFPS);
    stats_.maxFPS = static_cast<float>(config_.targetFPS);

    // Reset FPS samples
    float targetFPS = static_cast<float>(config_.targetFPS);
    std::fill(fpsSamples_, fpsSamples_ + FPS_SAMPLE_COUNT, targetFPS);
    fpsSampleIndex_ = 0;
}

void GameLoop::setUpdateCallback(LoopUpdateCallback callback) {
    updateCallback_ = callback;
}

void GameLoop::setRenderCallback(LoopRenderCallback callback) {
    renderCallback_ = callback;
}

void GameLoop::setFocusCallback(LoopFocusCallback callback) {
    focusCallback_ = callback;
}

void GameLoop::step(float deltaTime) {
    if (!initialized_) {
        return;
    }

    performUpdate(deltaTime * config_.timeScale);
    performRender(1.0f); // Full interpolation for single step
}

void GameLoop::setFrameSkipping(bool enabled, int maxSkip) {
    config_.maxFrameSkip = enabled ? std::max(1, maxSkip) : 0;
}

float GameLoop::getDeltaTime() const {
    return currentDeltaTime_;
}

float GameLoop::getInterpolation() const {
    return interpolation_;
}

float GameLoop::durationToSeconds(const Duration& duration) const {
    return std::chrono::duration<float>(duration).count();
}

void GameLoop::updateTiming(const TimePoint& currentTime) {
    float deltaTime = durationToSeconds(currentTime - lastUpdateTime_);

    // Clamp delta time to prevent spiral of death
    deltaTime = std::min(deltaTime, 0.25f);

    accumulator_ += deltaTime;
    currentDeltaTime_ = deltaTime;
    lastUpdateTime_ = currentTime;
}

void GameLoop::updateStats(float frameTime) {
    // Update frame time statistics
    stats_.frameTimeMs = frameTime * 1000.0f;

    // Calculate current FPS
    if (frameTime > 0.0f) {
        stats_.currentFPS = 1.0f / frameTime;
    }

    // Update FPS samples for average calculation
    fpsSamples_[fpsSampleIndex_] = stats_.currentFPS;
    fpsSampleIndex_ = (fpsSampleIndex_ + 1) % FPS_SAMPLE_COUNT;

    // Calculate average FPS
    float fpsSum = 0.0f;
    float minFPS = fpsSamples_[0];
    float maxFPS = fpsSamples_[0];

    for (int i = 0; i < FPS_SAMPLE_COUNT; ++i) {
        fpsSum += fpsSamples_[i];
        minFPS = std::min(minFPS, fpsSamples_[i]);
        maxFPS = std::max(maxFPS, fpsSamples_[i]);
    }

    stats_.averageFPS = fpsSum / FPS_SAMPLE_COUNT;
    stats_.minFPS = minFPS;
    stats_.maxFPS = maxFPS;
    stats_.averageFrameTimeMs = 1000.0f / stats_.averageFPS;
}

void GameLoop::performUpdate(float deltaTime) {
    if (updateCallback_) {
        updateCallback_(deltaTime);
    } else if (game_) {
        game_->update(deltaTime);
    }
}

void GameLoop::performRender(float interpolation) {
    if (renderCallback_) {
        renderCallback_(interpolation);
    } else if (game_) {
        game_->render();
    }
}

void GameLoop::handleFocusChange(bool hasFocus) {
    hasFocus_ = hasFocus;

    if (focusCallback_) {
        focusCallback_(hasFocus);
    }

    if (!hasFocus && config_.pauseOnFocusLoss) {
        // Reset timing when regaining focus
        if (hasFocus) {
            resume();
        }
    }
}

void GameLoop::limitFrameRate(const TimePoint& frameStart) {
    float targetFrameTime = 1.0f / config_.targetFPS;
    auto frameEnd = Clock::now();
    float actualFrameTime = durationToSeconds(frameEnd - frameStart);

    if (actualFrameTime < targetFrameTime) {
        float sleepTime = targetFrameTime - actualFrameTime;
        auto sleepDuration = std::chrono::duration<float>(sleepTime);
        std::this_thread::sleep_for(sleepDuration);
    }
}

bool GameLoop::shouldSkipFrame() const {
    // Skip frame if we're significantly behind
    return accumulator_ >= fixedDeltaTime_ * (config_.maxFrameSkip + 1);
}

} // namespace framework