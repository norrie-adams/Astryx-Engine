#pragma once
#include "scene/Registry.hpp"
#include "ecs/System.hpp"
#include "asset/AssetManager.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Renderer.hpp"
#include "core/Settings.hpp"
#include "memory/ArenaAllocator.hpp"
#include <memory>

class RenderSystem : System { 
private:
    AssetManager &m_AssetManager;
    Camera &m_Camera;
    std::unique_ptr<Shader> m_shadowShader;
    std::unique_ptr<Shader> m_sceneShader;

public:
    RenderSystem(std::shared_ptr<Registry> registry, AssetManager& assetManager, Camera& camera, PerformanceLevel level, ArenaAllocator& allocator) 
        : System(registry, allocator, level), m_AssetManager(assetManager), m_Camera(camera) {
            m_sceneShader = std::make_unique<Shader>("assets/shaders/main.vert", "assets/shaders/main.frag");
            m_shadowShader = std::make_unique<Shader>("assets/shaders/shadow_map.vert", "assets/shaders/shadow_map.frag");
            switch (level) {
                case PerformanceLevel::Low:
                    m_Allocator.createArena(16ULL * 1024 * 1024, ArenaLifetime::Frame); // 16mb, 256b alignment
                    break;
                case PerformanceLevel::Medium:
                    m_Allocator.createArena(32ULL * 1024 * 1024, ArenaLifetime::Frame); // 32mb, 256b alignment
                    break;
                case PerformanceLevel::High:
                    m_Allocator.createArena(64ULL * 1024 * 1024, ArenaLifetime::Frame); // 64mb, 256b alignment
                    break;
                case PerformanceLevel::Ultra:
                    m_Allocator.createArena(128ULL * 1024  * 1024, ArenaLifetime::Frame); // 128mb, 256b aligment
                    break;
            }
    };
    void render(Renderer& m_Renderer, int screenWidth, int screenHeight);

};