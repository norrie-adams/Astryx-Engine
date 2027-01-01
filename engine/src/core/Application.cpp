// Application
//
// Core engine runtime responsible for:
// - Initializing GLFW + OpenGL context (GLAD)
// - Creating window and managing lifecycle
// - Driving the main engine loop
// - Managing input, camera, renderer, and assets
//
// Frame execution order:
// 1. Compute deltaTime
// 2. Update viewport size
// 3. Process camera input
// 4. Render scene
// 5. Swap buffers
// 6. Poll events
//
// Notes:
// - Mouse input handled via GLFW callbacks
// - Camera is updated directly from input
// - Forward rendering only (no ECS, no batching yet)
// - Temporary global camera pointer used for mouse callback routing

#include "core/Application.hpp"
#include "asset/ModelLoader.hpp"
#include "core/Log.hpp"
#include "core/Settings.hpp"
#include "rendering/Camera.hpp"
#include "rendering/Renderer.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "ui/UIManager.hpp"
#include "scene/Registry.hpp"
#include "asset/AssetManager.hpp"
#include "stats/ecs/Entities.hpp"

// Globals
std::shared_ptr<Registry> g_Registry = nullptr;
std::shared_ptr<AssetManager> g_AssetManager = nullptr;

// Handles mouse movement and forwards deltas to active camera

static bool firstMouse = true;
static bool isMenuOpen = false;
static float lastX = 400.0f;
static float lastY = 300.0f;

// Mouse-look Function
void mouse_callback(GLFWwindow *window, double xposIn, double yposIn)
{
    ImGui_ImplGlfw_CursorPosCallback(window, xposIn, yposIn);
    Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
    if(!camera) {
        Log::Error("Camera is (somehow) null, so you can't look around! Its okay you can just mess around with the UI its interesting enough...");
    }

    if (camera && camera->isMenuOpen()) {
        firstMouse = true;
        return;
    }

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    if (camera)
    {
        camera->processMouseMovement(xoffset, yoffset);
    }
}

void Application::toggleInputMode(GLFWwindow* window) {
    ImGuiIO& io = ImGui::GetIO();
    if (g_Camera->isMenuOpen()) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); // UI
        io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    } else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); // Game
        io.ConfigFlags |= ImGuiConfigFlags_NoMouse;
        io.ConfigFlags &= ~ImGuiConfigFlags_NavEnableKeyboard;
    }
}

Application::Application() : m_ArenaAllocator(), m_Renderer(m_ArenaAllocator) {}

void Application::shutdown() {
    if (s_Window) {
        glfwSetWindowShouldClose(s_Window, GLFW_TRUE);
    }
}


Application::~Application()
{
    if (s_isShutDown) {
        return;
    }
    s_isShutDown = true;

    if (ImGui::GetCurrentContext() != nullptr) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    m_uiManager = nullptr;
    m_renderSystem = nullptr;
    g_AssetManager = nullptr;
    g_Registry = nullptr;
    g_Camera = nullptr;

    if (s_Window) {
        glfwDestroyWindow(s_Window);
        s_Window = nullptr;
    }

    glfwTerminate();
    m_ArenaAllocator.resetByLifetime(ArenaLifetime::Frame);
    m_ArenaAllocator.resetByLifetime(ArenaLifetime::Scene);
    m_ArenaAllocator.resetByLifetime(ArenaLifetime::Engine);
    Log::Info("Successfully shutdown engine");
}

// Initializes GLFW, OpenGL context, input system, renderer, and assets
bool Application::init()
{
    if (!glfwInit())
    {
        Log::Fatal("GLFW Init Failed");
        return false;
    }

#ifdef ASTRYX_USE_OPENGL_46
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
#else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
#endif

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    s_Window = glfwCreateWindow(800, 600, "Astryx Engine", NULL, NULL);
    if (!s_Window)
    {
        Log::Fatal("Window Creation Failed");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(s_Window);
    glfwSwapInterval(0);

    // GLAD init
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        Log::Fatal("Failed to initialize GLAD");
        return false;
    }

    #ifdef ASTRYX_USE_OPENGL_46
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback([](GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam) {
        if (severity != GL_DEBUG_SEVERITY_NOTIFICATION) {
            Log::Error("OpenGL Debug [", id, "]: ", message);
        }
        }, nullptr);
    #endif

    PerformanceLevel level = DefaultPerformanceLevel;
    switch(level) {
        case PerformanceLevel::Low:
            maxEntites = 65536; // 4-8mb
            break;
        case PerformanceLevel::Medium:
            maxEntites = 262144; // 16-32mb
            break;
        case PerformanceLevel::High:
            maxEntites = 1048576; // 64-128mb
            break;
        case PerformanceLevel::Ultra:
            maxEntites = 4194304; // 256-512mb
            break;
    }

    g_Registry = std::make_shared<Registry>(m_ArenaAllocator, maxEntites);
    g_AssetManager = std::make_shared<AssetManager>(m_ArenaAllocator, m_Renderer);
    g_Camera = std::make_unique<Camera>();
    m_inputManager = std::make_unique<InputManager>(m_ArenaAllocator);
    glfwSetWindowUserPointer(s_Window, g_Camera.get());

    m_inputConfigArenaID = m_inputManager->init(s_Window);
    m_inputManager->parseUserInput();
    
    // Initialize Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; 

    // Setup ImGui style
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplOpenGL3_Init("#version 330");  
    ImGui_ImplGlfw_InitForOpenGL(s_Window, false);

    // Sets keybinds since ImGui doesn't do it for us
    glfwSetMouseButtonCallback(s_Window, [](GLFWwindow* w, int b, int a, int m) { ImGui_ImplGlfw_MouseButtonCallback(w, b, a, m); });
    glfwSetScrollCallback(s_Window, [](GLFWwindow* w, double x, double y) { ImGui_ImplGlfw_ScrollCallback(w, x, y); });
    glfwSetKeyCallback(s_Window, [](GLFWwindow* w, int k, int s, int a, int m) { 
        InputManager::keyCallback(w, k, s, a, m);         
        ImGui_ImplGlfw_KeyCallback(w, k, s, a, m); 
    });
    glfwSetCharCallback(s_Window, [](GLFWwindow* w, unsigned int c) { ImGui_ImplGlfw_CharCallback(w, c); });
    
    glfwSetInputMode(s_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(s_Window, ::mouse_callback);

    glViewport(0, 0, 800, 600);
    #ifdef ASTRYX_USE_OPENGL_46
    m_Renderer.Init(maxEntites, level);
    #else
    m_Renderer.Init(maxEntites);
    #endif
    m_uiManager = std::make_unique<UIManager>(g_Registry);
    m_renderSystem = std::make_unique<RenderSystem>(g_Registry, *g_AssetManager, *g_Camera, level, m_ArenaAllocator, maxEntites);
    g_AssetManager->init(g_Registry);  

    return true;
}

void Application::renderUI() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    m_uiManager->drawUI();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// Main engine loop (runs until window close)
// Handles timing, input, updates, and rendering
void Application::run()
{
    while (!glfwWindowShouldClose(s_Window))
    {
        // Time
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - m_LastFrame;
        m_LastFrame = currentFrame;
        m_DeltaTime = deltaTime;

        glfwGetFramebufferSize(s_Window, &m_FramebufferWidth, &m_FramebufferHeight);
        glViewport(0, 0, m_FramebufferWidth, m_FramebufferHeight);

        // Input
        g_Camera->processInput(s_Window, deltaTime, m_inputConfigArenaID, m_ArenaAllocator);
        toggleInputMode(s_Window);

        // RenderFrame
        m_renderSystem->render(m_Renderer, m_FramebufferWidth, m_FramebufferHeight);

        // UI
        renderUI();

        glfwSwapBuffers(s_Window);
        glfwPollEvents();

        m_ArenaAllocator.resetByLifetime(ArenaLifetime::Frame);
    }
}