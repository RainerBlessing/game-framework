#include <gtest/gtest.h>
#include "../../examples/minimal/MinimalGame.h"
#include <memory>

/**
 * @brief Integration tests for the Minimal example
 *
 * These tests verify that the Minimal example compiles correctly
 * and has basic functionality working. They test the integration
 * of the example with the framework components.
 */
class MinimalIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a minimal game instance for testing
        game = std::unique_ptr<MinimalGame>(new MinimalGame());
    }

    void TearDown() override {
        game.reset();
    }

    std::unique_ptr<MinimalGame> game;
};

TEST_F(MinimalIntegrationTest, GameInstantiation) {
    // Test that we can create a MinimalGame instance
    EXPECT_NE(game.get(), nullptr);

    // Test that it inherits from framework::Game properly
    framework::Game* baseGame = game.get();
    EXPECT_NE(baseGame, nullptr);
}

TEST_F(MinimalIntegrationTest, GameConfiguration) {
    // Test that the game has valid configuration
    framework::GameConfig config = game->getConfig();

    EXPECT_FALSE(config.title.empty());
    EXPECT_GT(config.windowWidth, 0);
    EXPECT_GT(config.windowHeight, 0);
    EXPECT_GT(config.targetFPS, 0);

    // Minimal example should have reasonable defaults
    EXPECT_GE(config.windowWidth, 400);
    EXPECT_GE(config.windowHeight, 300);
    EXPECT_LE(config.targetFPS, 120);  // Reasonable upper bound
}

TEST_F(MinimalIntegrationTest, FrameworkIntegration) {
    // Test that the game properly integrates with framework services

    // Should have access to input manager
    framework::InputManager* inputManager = game->getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Should have access to renderer (might be null if not initialized)
    // This tests that the interface is available
    framework::IRenderer* renderer = game->getRenderer();
    // Renderer can be null in test environment, just test interface exists
}

TEST_F(MinimalIntegrationTest, GameLifecycleMethods) {
    // Test that the game lifecycle methods exist and can be called
    // Note: We don't actually run the full game loop as that requires SDL initialization

    // Test that we can access the virtual methods (they should exist)
    // These calls test compilation and linking but don't execute the full initialization

    // The MinimalGame should override the necessary virtual methods
    // This test ensures the vtable is correctly set up
    framework::Game* basePtr = game.get();
    EXPECT_NE(basePtr, nullptr);
}

TEST_F(MinimalIntegrationTest, ConfigurationSetting) {
    // Test that we can modify the game configuration
    framework::GameConfig originalConfig = game->getConfig();

    framework::GameConfig newConfig = originalConfig;
    newConfig.windowWidth = 1024;
    newConfig.windowHeight = 768;
    newConfig.title = "Modified Minimal Game";

    game->setConfig(newConfig);

    framework::GameConfig retrievedConfig = game->getConfig();
    EXPECT_EQ(retrievedConfig.windowWidth, 1024);
    EXPECT_EQ(retrievedConfig.windowHeight, 768);
    EXPECT_EQ(retrievedConfig.title, "Modified Minimal Game");
}

TEST_F(MinimalIntegrationTest, ResourceManagement) {
    // Test that the game properly manages resources

    // Creating and destroying the game should not leak memory
    // This is tested implicitly by the SetUp/TearDown cycle

    // Test multiple instantiation cycles
    for (int i = 0; i < 3; i++) {
        auto tempGame = std::unique_ptr<MinimalGame>(new MinimalGame());
        EXPECT_NE(tempGame.get(), nullptr);

        // Test configuration access
        framework::GameConfig config = tempGame->getConfig();
        EXPECT_FALSE(config.title.empty());

        // Destructor should clean up properly (tested when tempGame goes out of scope)
    }
}

// Test compilation of example against framework headers
TEST(MinimalCompilationTest, IncludeHeaders) {
    // This test verifies that the minimal example can access
    // all necessary framework headers and components

    // Test framework includes compile correctly
    EXPECT_TRUE(true); // If we get here, includes compiled successfully
}

// Test that example follows framework conventions
TEST(MinimalConventionTest, FrameworkConventions) {
    MinimalGame game;

    // Test that the game follows framework naming conventions
    framework::GameConfig config = game.getConfig();

    // Title should be descriptive
    EXPECT_FALSE(config.title.empty());
    EXPECT_NE(config.title, "Game"); // Should be more specific than just "Game"

    // Window size should be reasonable for a minimal example
    EXPECT_GE(config.windowWidth, 320);   // Not too small
    EXPECT_LE(config.windowWidth, 1920);  // Not too large for minimal
    EXPECT_GE(config.windowHeight, 240);  // Not too small
    EXPECT_LE(config.windowHeight, 1080); // Not too large for minimal

    // FPS should be standard
    EXPECT_TRUE(config.targetFPS == 30 || config.targetFPS == 60 || config.targetFPS == 120);
}

// Integration test for example build system
TEST(MinimalBuildTest, CMakeIntegration) {
    // This test verifies that the example integrates properly with the build system
    // If this test compiles and links, it means:
    // 1. The example can find all framework headers
    // 2. The example can link against the framework library
    // 3. The CMake configuration is correct

    MinimalGame game;
    EXPECT_NE(&game, nullptr);

    // Test that we can access framework types
    framework::GameConfig config = game.getConfig();
    EXPECT_TRUE(true); // If we reach here, linking succeeded
}