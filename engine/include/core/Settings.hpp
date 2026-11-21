#pragma once
#include <cstdint>

enum class PerformanceLevel : uint8_t {
    Low,
    Medium = 0,
    High,
    Ultra
};

constexpr PerformanceLevel DefaultPerformanceLevel = PerformanceLevel::Medium;