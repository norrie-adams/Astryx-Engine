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
    ArenaID m_renderEntitesStorageID;
    ArenaID m_lightEntitesStorageID;
    ArenaID m_ssboObjectsStorageID;
    ArenaID m_drawCommandsStorageID;
    RenderSystem(std::shared_ptr<Registry> registry, AssetManager& assetManager, Camera& camera, PerformanceLevel level, ArenaAllocator& allocator, uint32_t maxEntites);
    void render(Renderer& m_Renderer, int screenWidth, int screenHeight);
};