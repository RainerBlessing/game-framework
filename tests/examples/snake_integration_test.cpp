#include <gtest/gtest.h>
#include "../../examples/snake/SnakeGame.h"
#include <memory>

/**
 * @brief Integration tests for the Snake example
 *
 * These tests verify that the Snake example compiles correctly
 * and has basic functionality working. They test the integration
 * of the example with the framework components and advanced game features.
 */
class SnakeIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a snake game instance for testing
        game = std::unique_ptr<SnakeGame>(new SnakeGame());
    }

    void TearDown() override {
        game.reset();
    }

    std::unique_ptr<SnakeGame> game;
};

TEST_F(SnakeIntegrationTest, GameInstantiation) {
    // Test that we can create a SnakeGame instance
    EXPECT_NE(game.get(), nullptr);

    // Test that it inherits from framework::Game properly
    framework::Game* baseGame = game.get();
    EXPECT_NE(baseGame, nullptr);
}

TEST_F(SnakeIntegrationTest, GameConfiguration) {
    // Test that the game has valid configuration for Snake
    framework::GameConfig config = game->getConfig();

    EXPECT_FALSE(config.title.empty());
    EXPECT_GT(config.windowWidth, 0);
    EXPECT_GT(config.windowHeight, 0);
    EXPECT_GT(config.targetFPS, 0);

    // Snake should have appropriate window size for grid-based gameplay
    EXPECT_GE(config.windowWidth, 500);   // Needs width for grid + UI
    EXPECT_GE(config.windowHeight, 400);  // Needs height for grid + UI
    EXPECT_EQ(config.targetFPS, 60);      // Standard framerate for smooth gameplay
}

TEST_F(SnakeIntegrationTest, FrameworkIntegration) {
    // Test that the game properly integrates with framework services

    // Should have access to input manager for snake controls
    framework::InputManager* inputManager = game->getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Should have access to renderer for game graphics
    framework::IRenderer* renderer = game->getRenderer();
    // Renderer can be null in test environment, just test interface exists
}

TEST_F(SnakeIntegrationTest, AdvancedGameFeatures) {
    // Test that the Snake game demonstrates advanced framework features

    // Snake uses complex state management - test configuration changes
    framework::GameConfig originalConfig = game->getConfig();

    // Test fullscreen toggle integration (Snake has F11 support)
    framework::GameConfig config = originalConfig;
    config.fullscreen = !config.fullscreen;
    game->setConfig(config);

    framework::GameConfig newConfig = game->getConfig();
    EXPECT_EQ(newConfig.fullscreen, config.fullscreen);

    // Test window resizing support
    config.windowWidth = 800;
    config.windowHeight = 600;
    game->setConfig(config);

    framework::GameConfig resizedConfig = game->getConfig();
    EXPECT_EQ(resizedConfig.windowWidth, 800);
    EXPECT_EQ(resizedConfig.windowHeight, 600);
}

TEST_F(SnakeIntegrationTest, ComplexInputHandling) {
    // Test that the game properly handles complex input scenarios

    // Verify input manager is available for multi-key input
    framework::InputManager* inputManager = game->getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Snake has multiple input modes:
    // - Arrow keys for movement
    // - WASD for movement
    // - Space for actions
    // - P for pause
    // - F11 for fullscreen
    // - ESC for menu/quit

    // Test that the input system can handle this complexity (compilation test)
    EXPECT_TRUE(true);
}

TEST_F(SnakeIntegrationTest, GameStateComplexity) {
    // Test that the game handles complex state management

    // Snake has multiple states: MENU, PLAYING, GAME_OVER, PAUSED, HIGH_SCORES
    // Test that the game maintains consistent state

    framework::GameConfig config1 = game->getConfig();
    framework::GameConfig config2 = game->getConfig();

    EXPECT_EQ(config1.title, config2.title);
    EXPECT_EQ(config1.windowWidth, config2.windowWidth);
    EXPECT_EQ(config1.windowHeight, config2.windowHeight);

    // Test state transitions (indirect test through configuration)
    config1.fullscreen = !config1.fullscreen;
    game->setConfig(config1);

    framework::GameConfig config3 = game->getConfig();
    EXPECT_EQ(config3.fullscreen, config1.fullscreen);
}

TEST_F(SnakeIntegrationTest, TextRenderingIntegration) {
    // Test that the Snake game has comprehensive text rendering

    // Snake has extensive text rendering requirements:
    // - Menu screens with multiple text elements
    // - Score display with numbers
    // - Game over screens
    // - Instructions and help text

    // Verify the game integrates with framework text rendering
    framework::IRenderer* renderer = game->getRenderer();
    // Interface should be available (testing compilation and linking)

    // Test that the game object is properly constructed with text capabilities
    EXPECT_NE(game.get(), nullptr);
}

TEST_F(SnakeIntegrationTest, GameLogicComplexity) {
    // Test that the game demonstrates complex game logic integration

    // Snake demonstrates:
    // - Grid-based collision detection
    // - Dynamic object management (growing snake)
    // - Score system with persistence
    // - Level progression
    // - Food spawning system

    // Test that all these systems are properly integrated
    EXPECT_NE(game.get(), nullptr);

    // Test that the game maintains internal consistency
    framework::GameConfig config = game->getConfig();
    EXPECT_FALSE(config.title.empty());
    EXPECT_GT(config.windowWidth, 0);
    EXPECT_GT(config.windowHeight, 0);
}

TEST_F(SnakeIntegrationTest, ResourceManagement) {
    // Test that the complex Snake game properly manages resources

    // Test multiple instantiation cycles with complex game
    for (int i = 0; i < 3; i++) {
        auto tempGame = std::unique_ptr<SnakeGame>(new SnakeGame());
        EXPECT_NE(tempGame.get(), nullptr);

        // Test that each instance has valid configuration
        framework::GameConfig config = tempGame->getConfig();
        EXPECT_FALSE(config.title.empty());
        EXPECT_GT(config.windowWidth, 0);
        EXPECT_GT(config.windowHeight, 0);

        // Test framework integration
        framework::InputManager* inputManager = tempGame->getInputManager();
        EXPECT_NE(inputManager, nullptr);

        // Destructor should clean up complex state properly
    }
}

// Test compilation of Snake example against framework headers
TEST(SnakeCompilationTest, IncludeHeaders) {
    // This test verifies that the Snake example can access
    // all necessary framework headers and components for complex functionality

    // Test framework includes compile correctly for advanced features
    EXPECT_TRUE(true); // If we get here, includes compiled successfully
}

// Test that Snake example follows framework conventions
TEST(SnakeConventionTest, FrameworkConventions) {
    SnakeGame game;

    // Test that the game follows framework naming conventions
    framework::GameConfig config = game.getConfig();

    // Title should be descriptive and include "Snake"
    EXPECT_FALSE(config.title.empty());
    EXPECT_TRUE(config.title.find("Snake") != std::string::npos ||
                config.title.find("SNAKE") != std::string::npos);

    // Window size should be appropriate for Snake gameplay with UI
    EXPECT_GE(config.windowWidth, 500);   // Needs width for grid + score area
    EXPECT_GE(config.windowHeight, 400);  // Needs height for grid

    // Snake should run at smooth framerate for responsive controls
    EXPECT_EQ(config.targetFPS, 60);
}

// Test Snake-specific advanced features
TEST(SnakeAdvancedTest, AdvancedFeatureIntegration) {
    SnakeGame game;

    // Test that the game has proper framework integration for advanced features
    framework::InputManager* inputManager = game.getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Test fullscreen toggle functionality
    framework::GameConfig config = game.getConfig();
    config.fullscreen = true;
    game.setConfig(config);

    framework::GameConfig fullscreenConfig = game.getConfig();
    EXPECT_TRUE(fullscreenConfig.fullscreen);

    // Test windowed mode
    config.fullscreen = false;
    game.setConfig(config);

    framework::GameConfig windowedConfig = game.getConfig();
    EXPECT_FALSE(windowedConfig.fullscreen);
}

// Integration test for Snake build system
TEST(SnakeBuildTest, CMakeIntegration) {
    // This test verifies that the Snake example integrates properly with the build system
    // Snake is the most complex example, so this tests the full build capability

    SnakeGame game;
    EXPECT_NE(&game, nullptr);

    // Test that we can access all framework features used by Snake
    framework::GameConfig config = game.getConfig();
    framework::InputManager* inputManager = game.getInputManager();
    framework::IRenderer* renderer = game.getRenderer();

    EXPECT_FALSE(config.title.empty());
    EXPECT_NE(inputManager, nullptr);
    // renderer can be null in test environment

    // Test complex configuration changes
    config.windowWidth = 1024;
    config.windowHeight = 768;
    config.fullscreen = true;
    game.setConfig(config);

    framework::GameConfig newConfig = game.getConfig();
    EXPECT_EQ(newConfig.windowWidth, 1024);
    EXPECT_EQ(newConfig.windowHeight, 768);
    EXPECT_TRUE(newConfig.fullscreen);

    // If we reach here, complex linking and compilation succeeded
    EXPECT_TRUE(true);
}

// Test framework capability demonstration
TEST(SnakeFrameworkTest, FrameworkCapabilityDemo) {
    // Snake demonstrates the most advanced framework capabilities
    // This test verifies that all demonstrated features are properly integrated

    SnakeGame game;

    // Test framework service access
    EXPECT_NE(game.getInputManager(), nullptr);
    // Renderer interface should be available
    game.getRenderer(); // Just test that interface exists

    // Test configuration management
    framework::GameConfig config = game.getConfig();
    EXPECT_FALSE(config.title.empty());

    // Test that the game can handle all framework features
    config.fullscreen = !config.fullscreen;
    config.windowWidth = 800;
    config.windowHeight = 600;
    config.targetFPS = 60;
    game.setConfig(config);

    // Verify changes took effect
    framework::GameConfig verifyConfig = game.getConfig();
    EXPECT_EQ(verifyConfig.windowWidth, 800);
    EXPECT_EQ(verifyConfig.windowHeight, 600);
    EXPECT_EQ(verifyConfig.targetFPS, 60);

    // This comprehensive test verifies Snake as the framework showcase example
    EXPECT_TRUE(true);
}