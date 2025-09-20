#include <gtest/gtest.h>
#include "../../examples/minimal/MinimalGame.h"
#include "../../examples/pong/PongGame.h"
#include "../../examples/snake/SnakeGame.h"
#include <memory>
#include <vector>

/**
 * @brief Comprehensive integration tests for all examples
 *
 * These tests verify that all examples work together correctly,
 * follow consistent patterns, and properly integrate with the framework.
 */

// Test that all examples can be instantiated simultaneously
TEST(ExamplesIntegrationTest, SimultaneousInstantiation) {
    // Create instances of all examples
    auto minimal = std::unique_ptr<MinimalGame>(new MinimalGame());
    auto pong = std::unique_ptr<PongGame>(new PongGame());
    auto snake = std::unique_ptr<SnakeGame>(new SnakeGame());

    // All should be successfully created
    EXPECT_NE(minimal.get(), nullptr);
    EXPECT_NE(pong.get(), nullptr);
    EXPECT_NE(snake.get(), nullptr);

    // All should inherit from framework::Game
    framework::Game* minimalGame = minimal.get();
    framework::Game* pongGame = pong.get();
    framework::Game* snakeGame = snake.get();

    EXPECT_NE(minimalGame, nullptr);
    EXPECT_NE(pongGame, nullptr);
    EXPECT_NE(snakeGame, nullptr);
}

// Test that all examples follow consistent configuration patterns
TEST(ExamplesIntegrationTest, ConsistentConfiguration) {
    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // Get configurations from all examples
    framework::GameConfig minimalConfig = minimal.getConfig();
    framework::GameConfig pongConfig = pong.getConfig();
    framework::GameConfig snakeConfig = snake.getConfig();

    // All should have valid configurations
    EXPECT_FALSE(minimalConfig.title.empty());
    EXPECT_FALSE(pongConfig.title.empty());
    EXPECT_FALSE(snakeConfig.title.empty());

    // All should have reasonable window sizes
    EXPECT_GT(minimalConfig.windowWidth, 0);
    EXPECT_GT(minimalConfig.windowHeight, 0);
    EXPECT_GT(pongConfig.windowWidth, 0);
    EXPECT_GT(pongConfig.windowHeight, 0);
    EXPECT_GT(snakeConfig.windowWidth, 0);
    EXPECT_GT(snakeConfig.windowHeight, 0);

    // All should have valid frame rates
    EXPECT_GT(minimalConfig.targetFPS, 0);
    EXPECT_GT(pongConfig.targetFPS, 0);
    EXPECT_GT(snakeConfig.targetFPS, 0);

    // Frame rates should be standard values
    EXPECT_TRUE(minimalConfig.targetFPS == 30 || minimalConfig.targetFPS == 60 || minimalConfig.targetFPS == 120);
    EXPECT_TRUE(pongConfig.targetFPS == 30 || pongConfig.targetFPS == 60 || pongConfig.targetFPS == 120);
    EXPECT_TRUE(snakeConfig.targetFPS == 30 || snakeConfig.targetFPS == 60 || snakeConfig.targetFPS == 120);
}

// Test that all examples have consistent framework integration
TEST(ExamplesIntegrationTest, FrameworkIntegration) {
    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // All should have access to input manager
    EXPECT_NE(minimal.getInputManager(), nullptr);
    EXPECT_NE(pong.getInputManager(), nullptr);
    EXPECT_NE(snake.getInputManager(), nullptr);

    // All should have renderer interface available
    // (Renderer might be null in test environment, but interface should exist)
    minimal.getRenderer();  // Should not crash
    pong.getRenderer();     // Should not crash
    snake.getRenderer();    // Should not crash
}

// Test that examples demonstrate progressive complexity
TEST(ExamplesIntegrationTest, ProgressiveComplexity) {
    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    framework::GameConfig minimalConfig = minimal.getConfig();
    framework::GameConfig pongConfig = pong.getConfig();
    framework::GameConfig snakeConfig = snake.getConfig();

    // Minimal should be the simplest
    EXPECT_LE(minimalConfig.windowWidth, pongConfig.windowWidth);
    EXPECT_LE(minimalConfig.windowHeight, pongConfig.windowHeight);

    // Snake should be the most complex (largest or equal)
    EXPECT_GE(snakeConfig.windowWidth, pongConfig.windowWidth);
    EXPECT_GE(snakeConfig.windowHeight, pongConfig.windowHeight);

    // Titles should reflect increasing complexity
    EXPECT_TRUE(minimalConfig.title.find("Minimal") != std::string::npos ||
                minimalConfig.title.find("MINIMAL") != std::string::npos);
    EXPECT_TRUE(pongConfig.title.find("Pong") != std::string::npos ||
                pongConfig.title.find("PONG") != std::string::npos);
    EXPECT_TRUE(snakeConfig.title.find("Snake") != std::string::npos ||
                snakeConfig.title.find("SNAKE") != std::string::npos);
}

// Test that all examples can be configured consistently
TEST(ExamplesIntegrationTest, ConfigurationConsistency) {
    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // Test that all examples can handle common configuration changes
    std::vector<framework::Game*> games = {&minimal, &pong, &snake};

    for (framework::Game* game : games) {
        framework::GameConfig originalConfig = game->getConfig();

        // Test fullscreen toggle
        framework::GameConfig fullscreenConfig = originalConfig;
        fullscreenConfig.fullscreen = !originalConfig.fullscreen;
        game->setConfig(fullscreenConfig);

        framework::GameConfig retrievedConfig = game->getConfig();
        EXPECT_EQ(retrievedConfig.fullscreen, fullscreenConfig.fullscreen);

        // Test window size change
        framework::GameConfig resizeConfig = originalConfig;
        resizeConfig.windowWidth = 1024;
        resizeConfig.windowHeight = 768;
        game->setConfig(resizeConfig);

        framework::GameConfig resizedConfig = game->getConfig();
        EXPECT_EQ(resizedConfig.windowWidth, 1024);
        EXPECT_EQ(resizedConfig.windowHeight, 768);

        // Restore original configuration
        game->setConfig(originalConfig);
    }
}

// Test memory management across all examples
TEST(ExamplesIntegrationTest, MemoryManagement) {
    // Test that we can create and destroy multiple instances of each example
    for (int iteration = 0; iteration < 3; iteration++) {
        // Create all examples
        auto minimal = std::unique_ptr<MinimalGame>(new MinimalGame());
        auto pong = std::unique_ptr<PongGame>(new PongGame());
        auto snake = std::unique_ptr<SnakeGame>(new SnakeGame());

        // Verify they're created successfully
        EXPECT_NE(minimal.get(), nullptr);
        EXPECT_NE(pong.get(), nullptr);
        EXPECT_NE(snake.get(), nullptr);

        // Test basic functionality
        framework::GameConfig minimalConfig = minimal->getConfig();
        framework::GameConfig pongConfig = pong->getConfig();
        framework::GameConfig snakeConfig = snake->getConfig();

        EXPECT_FALSE(minimalConfig.title.empty());
        EXPECT_FALSE(pongConfig.title.empty());
        EXPECT_FALSE(snakeConfig.title.empty());

        // Test framework service access
        EXPECT_NE(minimal->getInputManager(), nullptr);
        EXPECT_NE(pong->getInputManager(), nullptr);
        EXPECT_NE(snake->getInputManager(), nullptr);

        // Objects will be destroyed when going out of scope
        // This tests that destructors clean up properly
    }
}

// Test that examples can coexist with different configurations
TEST(ExamplesIntegrationTest, CoexistenceWithDifferentConfigs) {
    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // Configure each example differently
    framework::GameConfig minimalConfig = minimal.getConfig();
    minimalConfig.windowWidth = 640;
    minimalConfig.windowHeight = 480;
    minimalConfig.fullscreen = false;
    minimal.setConfig(minimalConfig);

    framework::GameConfig pongConfig = pong.getConfig();
    pongConfig.windowWidth = 800;
    pongConfig.windowHeight = 600;
    pongConfig.fullscreen = false;
    pong.setConfig(pongConfig);

    framework::GameConfig snakeConfig = snake.getConfig();
    snakeConfig.windowWidth = 1024;
    snakeConfig.windowHeight = 768;
    snakeConfig.fullscreen = true;
    snake.setConfig(snakeConfig);

    // Verify each maintains its own configuration
    framework::GameConfig verifyMinimal = minimal.getConfig();
    framework::GameConfig verifyPong = pong.getConfig();
    framework::GameConfig verifySnake = snake.getConfig();

    EXPECT_EQ(verifyMinimal.windowWidth, 640);
    EXPECT_EQ(verifyPong.windowWidth, 800);
    EXPECT_EQ(verifySnake.windowWidth, 1024);

    EXPECT_EQ(verifyMinimal.windowHeight, 480);
    EXPECT_EQ(verifyPong.windowHeight, 600);
    EXPECT_EQ(verifySnake.windowHeight, 768);

    EXPECT_FALSE(verifyMinimal.fullscreen);
    EXPECT_FALSE(verifyPong.fullscreen);
    EXPECT_TRUE(verifySnake.fullscreen);
}

// Test compilation and linking integrity for all examples
TEST(ExamplesCompilationTest, AllExamplesCompileAndLink) {
    // This test verifies that all examples compile and link correctly
    // If this test passes, it means:
    // 1. All examples can find framework headers
    // 2. All examples link against framework library correctly
    // 3. CMake configuration works for all examples
    // 4. No symbol conflicts between examples

    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // Test that we can access framework through each example
    EXPECT_NE(minimal.getInputManager(), nullptr);
    EXPECT_NE(pong.getInputManager(), nullptr);
    EXPECT_NE(snake.getInputManager(), nullptr);

    // Test that each has unique, valid configuration
    EXPECT_NE(minimal.getConfig().title, pong.getConfig().title);
    EXPECT_NE(pong.getConfig().title, snake.getConfig().title);
    EXPECT_NE(minimal.getConfig().title, snake.getConfig().title);

    EXPECT_TRUE(true); // If we reach here, compilation and linking succeeded
}

// Test that examples provide good learning progression
TEST(ExamplesLearningTest, LearningProgression) {
    // Test that examples provide a good learning progression for developers

    MinimalGame minimal;
    PongGame pong;
    SnakeGame snake;

    // Minimal should have the smallest footprint
    framework::GameConfig minimalConfig = minimal.getConfig();

    // Pong should demonstrate intermediate features
    framework::GameConfig pongConfig = pong.getConfig();

    // Snake should demonstrate advanced features
    framework::GameConfig snakeConfig = snake.getConfig();

    // Each should build upon the previous in logical progression
    // This is reflected in their increasing complexity requirements

    // Minimal: Basic framework usage
    EXPECT_GT(minimalConfig.windowWidth, 0);
    EXPECT_GT(minimalConfig.windowHeight, 0);

    // Pong: Game mechanics + input handling
    EXPECT_GE(pongConfig.windowWidth, minimalConfig.windowWidth);
    EXPECT_GE(pongConfig.windowHeight, minimalConfig.windowHeight);

    // Snake: Advanced features + state management + text rendering
    EXPECT_GE(snakeConfig.windowWidth, 500); // Needs room for grid + UI
    EXPECT_GE(snakeConfig.windowHeight, 400); // Needs room for game area

    // All should use standard framerates appropriate for their complexity
    EXPECT_TRUE(minimalConfig.targetFPS >= 30);
    EXPECT_TRUE(pongConfig.targetFPS >= 30);
    EXPECT_TRUE(snakeConfig.targetFPS >= 30);
}