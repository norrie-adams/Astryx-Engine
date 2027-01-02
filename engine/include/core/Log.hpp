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
    struct LogEntry {
        LogLevel level;
        std::string message;
    };

    Log() : m_loggerThread([this]() { processLogs(); }) {}
    ~Log() {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_finishedProcessing = true;
        }
        m_conditionVar.notify_one();
    }

    static Log& getInstance() {
        static Log instance;
        return instance;
    }

    // Prevent moving/copying
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;

    void processLogs();

    template <typename... Args>
    void log(LogLevel level, Args&&... args) {
        std::ostringstream outString;
        (outString << ... << std::forward<Args>(args));
        // Locks within scope, safely pushes to queue, and then is unlocked when it goes out of scope
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_logEntries.push({level, outString.str()});
        }
        m_conditionVar.notify_one();
    };

    bool m_inStatusLine = false;
    std::chrono::steady_clock::time_point m_lastStatusTime{};
    void breakStatusLine() {
        if (m_inStatusLine) {
            std::cout << '\n';
            m_inStatusLine = false;
        }
    }

    [[noreturn]] void Log::fatalImpl(const std::string& message) {
        breakStatusLine();
        std::cout << std::flush;
        std::cerr << "\033[91m[FATAL] " << message << "\033[0m\n" << std::flush;
        std::abort();
    }

    std::mutex m_mutex;
    std::queue<LogEntry> m_logEntries;
    std::condition_variable m_conditionVar;
    bool m_finishedProcessing = false;
    std::jthread m_loggerThread; // declared last because of destruction order

public: 
    static std::string formatBytes(std::size_t bytes);
    static void flush();

    template<typename... Args>
    static void Status(Args... args) {
        getInstance().log(LogLevel::Status, args...);
    }

    template<typename... Args>
    static void Info(Args... args) {
        getInstance().log(LogLevel::Info, args...);
    }

    template<typename... Args> 
    static void Warn(Args... args) {
        getInstance().log(LogLevel::Warn, args...);
    }

    template<typename... Args>
    static void Error(Args... args) {
        getInstance().log(LogLevel::Error, args...);
    }

    template<typename... Args>
    [[noreturn]] static void Fatal(Args&&... args) {
        std::ostringstream outString;
        (outString << ... << std::forward<Args>(args));
        getInstance().fatalImpl(outString.str());
    }
};
