#include "core/Log.hpp"
#include <cstdio>
#include <iostream>
#include <cstdlib>

std::string Log::formatBytes(std::size_t bytes) {
    constexpr const char* units[] = {"B", "KB", "MB", "GB"};
    int unitIndex = 0;
    double size = static_cast<double>(bytes);

    while (size >= 1024.0 && unitIndex < 3) {
        size /= 1024.0;
        unitIndex++;
    }

    char buffer[32];
    if (unitIndex == 0) {
        std::snprintf(buffer, sizeof(buffer), "%zu B", bytes);
    } else {
        std::snprintf(buffer, sizeof(buffer), "%.2f %s", size, units[unitIndex]);
    }
    return std::string(buffer);
}