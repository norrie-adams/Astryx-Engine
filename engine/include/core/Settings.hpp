#pragma once
#include <cstdint>

enum class PerformanceLevel : uint8_t {
    Low,
    Medium,
    High,
    Ultra
};

constexpr PerformanceLevel DefaultPerformanceLevel = PerformanceLevel::Medium;

constexpr int maxInputConfigNum = 50;