#include <gtest/gtest.h>
#include "../../framework/core/Game.h"
#include "../../framework/core/Config.h"
#include "../../framework/assets/AssetManager.h"
#include "../../framework/rendering/Surface.h"

// Simple test for GameConfig
TEST(FrameworkTest, GameConfigDefaults) {
    framework::GameConfig config;

    EXPECT_EQ(config.title, "Framework Game");
    EXPECT_EQ(config.windowWidth, 800);
    EXPECT_EQ(config.windowHeight, 600);
    EXPECT_EQ(config.targetFPS, 60);
    EXPECT_FALSE(config.fullscreen);
    EXPECT_TRUE(config.vsyncEnabled);
    EXPECT_TRUE(config.resizable);
}

// Simple test for Config
TEST(FrameworkTest, ConfigBasics) {
    framework::Config config;

    // Test setting and getting values
    config.setInt("test_int", 42);
    config.setString("test_string", "hello");
    config.setBool("test_bool", true);
    config.setFloat("test_float", 3.14f);

    EXPECT_EQ(config.getInt("test_int", 0), 42);
    EXPECT_EQ(config.getString("test_string", ""), "hello");
    EXPECT_TRUE(config.getBool("test_bool", false));
    EXPECT_FLOAT_EQ(config.getFloat("test_float", 0.0f), 3.14f);

    // Test defaults for non-existent keys
    EXPECT_EQ(config.getInt("nonexistent", 123), 123);
    EXPECT_EQ(config.getString("nonexistent", "default"), "default");
}

// Simple test for AssetManager
TEST(FrameworkTest, AssetManagerBasics) {
    framework::AssetManager assetManager;

    // Test initial state
    EXPECT_EQ(assetManager.getMemoryUsage(), 0);
    EXPECT_EQ(assetManager.getMemoryLimit(), 0);  // Unlimited by default

    // Test setting memory limit
    assetManager.setMemoryLimit(1024 * 1024);  // 1MB
    EXPECT_EQ(assetManager.getMemoryLimit(), 1024 * 1024);

    // Test base path
    assetManager.setBasePath("/test/path/");
    EXPECT_EQ(assetManager.getBasePath(), "/test/path/");
}

// Simple test for Surface creation
TEST(FrameworkTest, SurfaceCreation) {
    framework::Surface surface(100, 100, 32);

    EXPECT_EQ(surface.getWidth(), 100);
    EXPECT_EQ(surface.getHeight(), 100);

    // Test surface operations don't crash
    surface.fill(255, 0, 0);  // Fill with red

    surface.lock();
    surface.setPixel(50, 50, 255, 0, 0);  // Set pixel to red
    Uint8 r, g, b;
    surface.getPixel(50, 50, r, g, b);
    surface.unlock();

    // Color might not be exact due to pixel format conversion, but red channel should be high
    EXPECT_GT(r, 200);
    EXPECT_LT(g, 50);
    EXPECT_LT(b, 50);
}

// Test Color struct
TEST(FrameworkTest, ColorStruct) {
    framework::Color defaultColor;
    EXPECT_EQ(defaultColor.r, 0);
    EXPECT_EQ(defaultColor.g, 0);
    EXPECT_EQ(defaultColor.b, 0);
    EXPECT_EQ(defaultColor.a, 255);

    framework::Color customColor(100, 150, 200, 128);
    EXPECT_EQ(customColor.r, 100);
    EXPECT_EQ(customColor.g, 150);
    EXPECT_EQ(customColor.b, 200);
    EXPECT_EQ(customColor.a, 128);

    // Test predefined colors
    framework::Color red = framework::Color::Red();
    EXPECT_EQ(red.r, 255);
    EXPECT_EQ(red.g, 0);
    EXPECT_EQ(red.b, 0);

    framework::Color yellow = framework::Color::Yellow();
    EXPECT_EQ(yellow.r, 255);
    EXPECT_EQ(yellow.g, 255);
    EXPECT_EQ(yellow.b, 0);
}