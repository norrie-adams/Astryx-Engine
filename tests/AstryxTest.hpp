#pragma once
#include "scene/Registry.hpp"
#include "core/Settings.hpp"
#include "ecs/System.hpp"
#include "input/InputManager.hpp"
#include "gtest/gtest.h"
#include <memory>
#include <sstream>
#include <iostream>

class AstryxTest : public ::testing::Test {
protected:
    void SetUp() override {
        testRegistry = std::make_shared<Registry>(allocator, maxEntites);
        testSystem = std::make_shared<System>(testRegistry, allocator, DefaultPerformanceLevel, maxEntites);
        testInputManager = std::make_shared<InputManager>(allocator);
        Log::flush(); // Clear anything queued before this test started
        oldCout = std::cout.rdbuf(buffer.rdbuf()); // Redirect std::cout to buffer
    }

    void TearDown() override {
        Log::flush();
        std::cout.rdbuf(oldCout);
    }

    std::shared_ptr<Registry> testRegistry;
    std::shared_ptr<System> testSystem;
    std::shared_ptr<InputManager> testInputManager;
    ArenaAllocator allocator;
    uint32_t maxEntites = 100; 

    std::stringstream buffer;
    std::streambuf* oldCout = nullptr;
};