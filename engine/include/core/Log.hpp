#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include <sstream>
#include <utility>
#include <mutex>
#include <thread>
#include <queue>
#include <condition_variable>

enum class LogLevel {
    Status,
    Info,
    Warn,
    Error,
    Fatal
};

class Log {
private:
    Log() : m_loggerThread([this]() { processLogs(); }) {}

    std::jthread m_loggerThread;
    std::mutex m_mutex;
    std::queue<std::string> m_logMessages;
    std::queue<LogLevel> m_logLevels;
    std::condition_variable m_conditionVar;
    bool m_finishedProcessing = false;
    void processLogs();

    template <typename... Args>
    void log(LogLevel level, Args... args) {
        std::ostringstream outString;
        (outString << ... << std::forward<Args>(args))
        // Locks within scope, safely pushes to queue, and then is unlocked when it goes out of scope
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_logMessages.push(outString.str());
            m_logLevels.push(level);
        }
        m_conditionVar.notify_one();
    };

    static inline bool s_inStatusLine = false;
    static inline auto s_lastStatusTime = std::chrono::steady_clock::time_point{};
    static void breakStatusLine() {
        if (s_inStatusLine) {
            std::cout << '\n';
            s_inStatusLine = false;
        }
    }

public: 
    static std::string formatBytes(std::size_t bytes);

    template<typename... Args>
    static void Status(Args... args) {
        log(Status, args...);
    }

    template<typename... Args>
    static void Info(Args... args) {
        log(Info, args...);
    }

    template<typename... Args> 
    static void Warn(Args... args) {
        log(Warn, args...);
    }

    template<typename... Args>
    static void Error(Args... args) {
        log(Error, args...);
    }

    template<typename... Args>
    static void Fatal(Args... args) {
        log(Fatal, args...);
    }
};
