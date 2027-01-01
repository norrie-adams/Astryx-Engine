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

void Log::processLogs() {
    while (true) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_conditionVar.wait(lock, [this]() { return !m_logEntries.empty() || m_finishedProcessing; });

        if (m_finishedProcessing && m_logEntries.empty()) {
            break;
        }

        std::queue<LogEntry> localEntries;
        std::swap(m_logEntries, localEntries);
        lock.unlock();

        while (!localEntries.empty()) {
            const LogEntry& entry = localEntries.front();
            switch (entry.level) {
                case LogLevel::Status: {
                    const auto now = std::chrono::steady_clock::now();
                    if (now - m_lastStatusTime >= std::chrono::seconds(1)) {
                        m_lastStatusTime = now;
                        std::cout << "\r\033[36m[STATUS] " << entry.message << "\033[0m\033[K" << std::flush;
                        m_inStatusLine = true;
                    }
                    break;
                }
                case LogLevel::Info:
                    breakStatusLine();
                    std::cout << "\033[32m[INFO] ";
                    std::cout << entry.message << "\033[0m\n";
                    break;
                case LogLevel::Warn:
                    breakStatusLine();
                    std::cout << "\033[33m[WARN] ";
                    std::cout << entry.message << "\033[0m\n";
                    break;
                case LogLevel::Error:
                    breakStatusLine();
                    std::cout << "\033[31m[ERROR] ";
                    std::cout << entry.message << "\033[0m\n";
                    break;
                case LogLevel::Fatal:
                    breakStatusLine();
                    std::cout << "\033[91m[FATAL] ";
                    std::cout << entry.message << "\033[0m\n";
                    std::abort();
                    break;
            }
            localEntries.pop();
        }
    }
}