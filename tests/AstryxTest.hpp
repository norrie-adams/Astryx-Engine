#pragma once
#include "scene/Registry.hpp"
#include "core/Settings.hpp"
#include "ecs/System.hpp"
#include "gtest/gtest.h"
#include <memory>

class AstryxTest : public ::testing::Test {
protected:
    void SetUp() override {
        testRegistry = std::make_shared<Registry>(allocator, maxEntites);
        testSystem = std::make_shared<System>(testRegistry, allocator, DefaultPerformanceLevel, maxEntites);
    }
    std::shared_ptr<Registry> testRegistry;
    std::shared_ptr<System> testSystem;
    ArenaAllocator allocator;
    uint32_t maxEntites = 100; 
};