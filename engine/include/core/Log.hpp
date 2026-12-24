#pragma once
#include <iostream>
#include <string>
#include <chrono>

class Log {
private:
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
        const auto now = std::chrono::steady_clock::now();

        if (now - s_lastStatusTime < std::chrono::seconds(1)) {
            return;
        }
        s_lastStatusTime = now;

        std::cout << "\r\033[36m[STATUS] ";
        (std::cout << ... << args) << "\033[0m\033[K" << std::flush;
        s_inStatusLine = true;
    }


    template<typename... Args>
    static void Info(Args... args) {
        breakStatusLine();
        std::cout << "\033[32m[INFO] ";
        (std::cout << ... << args) << "\033[0m\n";
    }

    template<typename... Args> 
    static void Warn(Args... args) {
        breakStatusLine();
        std::cout << "\033[33m[WARN] ";
        (std::cout << ... << args) << "\033[0m\n";
    }

    template<typename... Args>
    static void Error(Args... args) {
        breakStatusLine();
        std::cout << "\033[31m[ERROR] ";
        (std::cout << ... << args) << "\033[0m\n";
    }

    template<typename... Args>
    static void Fatal(Args... args) {
        breakStatusLine();
        std::cout << "\033[91m[FATAL] ";
        (std::cout << ... << args) << "\033[0m\n";
        std::abort();
    }
};
