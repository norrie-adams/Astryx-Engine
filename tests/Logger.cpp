#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Logger.hpp"

#include <chrono>
#include <thread>

TEST_F(LogTest, PrintInfoMessage) {
    Log::Info("Engine initialized v", 1);
    Log::Info("Uploaded Shader: ", "basic.vert");

    Log::flush(); // Wait for background thread to finish printing
    std::string output = buffer.str();

    EXPECT_NE(output.find("[INFO] Engine initialized v1"), std::string::npos);
    EXPECT_NE(output.find("[INFO] Uploaded Shader: basic.vert"), std::string::npos);
}

TEST_F(LogTest, PrintWarnMessage) {
    Log::Warn("Vertice count on cube.obj: ", 0);
    Log::Warn("Custom Shader Upload is empty: ", "basic.vert");

    Log::flush();
    std::string output = buffer.str();

    EXPECT_NE(output.find("[WARN] Vertice count on cube.obj: 0"), std::string::npos);
    EXPECT_NE(output.find("[WARN] Custom Shader Upload is empty: basic.vert"), std::string::npos);
}

TEST_F(LogTest, PrintErrorMessage) {
    Log::Error("Failed to compile shader: ", "basic.frag");
    Log::Error("Missing texture ID: ", 404);

    Log::flush();
    std::string output = buffer.str();

    EXPECT_NE(output.find("[ERROR] Failed to compile shader: basic.frag"), std::string::npos);
    EXPECT_NE(output.find("[ERROR] Missing texture ID: 404"), std::string::npos);
}

TEST_F(LogTest, PrintFatalMessageAndAborts) {
    EXPECT_DEATH(
        {
            Log::Fatal("Unrecoverable OpenGL context loss: code ", -1);
            std::this_thread::sleep_for(std::chrono::seconds(2));
        },
        testing::HasSubstr("[FATAL] Unrecoverable OpenGL context loss: code -1")
    );
}
