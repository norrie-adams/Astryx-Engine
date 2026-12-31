#pragma once

// Graphics & Windowing
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// GLM Math
#define GLM_ENABLE_EXPERIMENTAL

// Engine Systems
#include "rendering/Camera.hpp"
#include "rendering/Renderer.hpp"
#include "rendering/RenderSystem.hpp"
#include "ui/UIManager.hpp"
#include "input/InputManager.hpp"
#include "Settings.hpp"

// Standard Library
#include <memory>
#include <cstdint>

class Application
{
public:
    ~Application();
    Application();

    void mouse_callback(GLFWwindow *window, double xposIn, double yposIn);
    bool init();
    void run();
    static void shutdown();
    std::shared_ptr<Registry> getRegistry() const { return g_Registry; }
    void toggleInputMode(GLFWwindow* window);
    PerformanceLevel getPerformanceLevel() const { return m_performanceLevel; }
    void setPerformanceLevel(PerformanceLevel level) { m_performanceLevel = level; }

private:
    void renderUI();

    inline static GLFWwindow *s_Window = nullptr;
    const unsigned int m_Width = 800;
    const unsigned int m_Height = 600;
    inline static bool s_isShutDown = false;
    uint32_t maxEntites;

    std::unique_ptr<Camera> g_Camera;
    std::unique_ptr<UIManager> m_uiManager;
    std::unique_ptr<RenderSystem> m_renderSystem;
    std::unique_ptr<InputManager> m_inputManager;
    Renderer m_Renderer;
	ArenaAllocator m_ArenaAllocator;
    ArenaID m_inputConfigArenaID;

    int m_FramebufferWidth = 800;
    int m_FramebufferHeight = 600;

    PerformanceLevel m_performanceLevel;

    // Timing
    float m_LastFrame = 0.0f;
    float m_DeltaTime = 0.0f;
};