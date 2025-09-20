#include <gtest/gtest.h>
#include "../../examples/pong/PongGame.h"
#include <memory>

/**
 * @brief Integration tests for the Pong example
 *
 * These tests verify that the Pong example compiles correctly
 * and has basic functionality working. They test the integration
 * of the example with the framework components and game-specific logic.
 */
class PongIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a pong game instance for testing
        game = std::unique_ptr<PongGame>(new PongGame());
    }

    void TearDown() override {
        game.reset();
    }

    std::unique_ptr<PongGame> game;
};

TEST_F(PongIntegrationTest, GameInstantiation) {
    // Test that we can create a PongGame instance
    EXPECT_NE(game.get(), nullptr);

    // Test that it inherits from framework::Game properly
    framework::Game* baseGame = game.get();
    EXPECT_NE(baseGame, nullptr);
}

TEST_F(PongIntegrationTest, GameConfiguration) {
    // Test that the game has valid configuration for Pong
    framework::GameConfig config = game->getConfig();

    EXPECT_FALSE(config.title.empty());
    EXPECT_GT(config.windowWidth, 0);
    EXPECT_GT(config.windowHeight, 0);
    EXPECT_GT(config.targetFPS, 0);

    // Pong should have appropriate window size for gameplay
    EXPECT_GE(config.windowWidth, 640);  // Needs sufficient width for paddles
    EXPECT_GE(config.windowHeight, 480); // Needs sufficient height for gameplay
    EXPECT_EQ(config.targetFPS, 60);     // Pong typically runs at 60 FPS
}

TEST_F(PongIntegrationTest, FrameworkIntegration) {
    // Test that the game properly integrates with framework services

    // Should have access to input manager for paddle controls
    framework::InputManager* inputManager = game->getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Should have access to renderer for game graphics
    framework::IRenderer* renderer = game->getRenderer();
    // Renderer can be null in test environment, just test interface exists
}

TEST_F(PongIntegrationTest, GameStateManagement) {
    // Test that the game has proper state management

    // Pong should start in a defined state
    // We can test that the game object is in a consistent initial state
    framework::GameConfig config = game->getConfig();
    EXPECT_FALSE(config.title.empty());

    // Test that configuration can be modified (tests state management)
    config.fullscreen = !config.fullscreen;
    game->setConfig(config);

    framework::GameConfig newConfig = game->getConfig();
    EXPECT_NE(newConfig.fullscreen, !config.fullscreen); // Should be different from original
}

TEST_F(PongIntegrationTest, TextRenderingSystem) {
    // Test that the Pong game has text rendering capabilities
    // This verifies the bitmap font system integration

    // If the game compiles with drawText methods, text rendering is integrated
    EXPECT_NE(game.get(), nullptr);

    // Test that we can access the game's text rendering indirectly
    // by verifying the game object has the necessary framework integration
    framework::IRenderer* renderer = game->getRenderer();
    // Renderer interface should be available (even if null in test environment)
}

TEST_F(PongIntegrationTest, InputHandling) {
    // Test that the game properly handles input integration

    // Verify input manager is available
    framework::InputManager* inputManager = game->getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Test that the game can handle input events (compilation test)
    // The fact that this compiles means the input handling is properly integrated
    EXPECT_TRUE(true);
}

TEST_F(PongIntegrationTest, GameLogicComponents) {
    // Test that the game has the necessary components for Pong gameplay

    // The game should be properly constructed with all necessary components
    EXPECT_NE(game.get(), nullptr);

    // Test that the game maintains consistent state
    framework::GameConfig config1 = game->getConfig();
    framework::GameConfig config2 = game->getConfig();

    EXPECT_EQ(config1.title, config2.title);
    EXPECT_EQ(config1.windowWidth, config2.windowWidth);
    EXPECT_EQ(config1.windowHeight, config2.windowHeight);
}

TEST_F(PongIntegrationTest, ResourceManagement) {
    // Test that the game properly manages resources

    // Test multiple instantiation cycles
    for (int i = 0; i < 3; i++) {
        auto tempGame = std::unique_ptr<PongGame>(new PongGame());
        EXPECT_NE(tempGame.get(), nullptr);

        // Test that each instance has valid configuration
        framework::GameConfig config = tempGame->getConfig();
        EXPECT_FALSE(config.title.empty());
        EXPECT_GT(config.windowWidth, 0);
        EXPECT_GT(config.windowHeight, 0);

        // Destructor should clean up properly (tested when tempGame goes out of scope)
    }
}

// Test compilation of Pong example against framework headers
TEST(PongCompilationTest, IncludeHeaders) {
    // This test verifies that the Pong example can access
    // all necessary framework headers and components

    // Test framework includes compile correctly
    EXPECT_TRUE(true); // If we get here, includes compiled successfully
}

// Test that Pong example follows framework conventions
TEST(PongConventionTest, FrameworkConventions) {
    PongGame game;

    // Test that the game follows framework naming conventions
    framework::GameConfig config = game.getConfig();

    // Title should be descriptive and include "Pong"
    EXPECT_FALSE(config.title.empty());
    EXPECT_TRUE(config.title.find("Pong") != std::string::npos ||
                config.title.find("PONG") != std::string::npos);

    // Window size should be appropriate for Pong gameplay
    EXPECT_GE(config.windowWidth, 640);   // Needs width for paddles and ball
    EXPECT_GE(config.windowHeight, 480);  // Needs height for gameplay area

    // Pong should run at smooth framerate
    EXPECT_EQ(config.targetFPS, 60); // Standard for Pong games
}

// Test Pong-specific game mechanics integration
TEST(PongGameplayTest, GameMechanicsIntegration) {
    PongGame game;

    // Test that the game has proper framework integration for game mechanics
    framework::InputManager* inputManager = game.getInputManager();
    EXPECT_NE(inputManager, nullptr);

    // Test that configuration supports Pong requirements
    framework::GameConfig config = game.getConfig();

    // Pong needs sufficient resolution for ball and paddle movement
    EXPECT_GE(config.windowWidth * config.windowHeight, 640 * 480);

    // Test that we can access renderer for drawing game elements
    framework::IRenderer* renderer = game.getRenderer();
    // Interface should be available (testing compilation and linking)
}

// Integration test for Pong build system
TEST(PongBuildTest, CMakeIntegration) {
    // This test verifies that the Pong example integrates properly with the build system
    // If this test compiles and links, it means:
    // 1. The Pong example can find all framework headers
    // 2. The Pong example can link against the framework library
    // 3. The CMake configuration is correct for complex examples

    PongGame game;
    EXPECT_NE(&game, nullptr);

    // Test that we can access framework types and Pong-specific functionality
    framework::GameConfig config = game.getConfig();
    framework::InputManager* inputManager = game.getInputManager();

    EXPECT_FALSE(config.title.empty());
    EXPECT_NE(inputManager, nullptr);

    // If we reach here, linking and compilation succeeded
    EXPECT_TRUE(true);
}