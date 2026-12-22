#include "rendering/RenderSystem.hpp"
#include "ecs/System.hpp"
#include "scene/Registry.hpp"
#include "ecs/Entity.hpp"
#include "ecs/components/Components.hpp"
#include "asset/AssetManager.hpp"
#include "stats/renderer/RendererStats.hpp"
#include "rendering/Renderer.hpp"
#include "rendering/Mesh.hpp"
#include "rendering/Camera.hpp"
#include <vector>
#include <cstdint>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

RenderSystem::RenderSystem(std::shared_ptr<Registry> registry, AssetManager& assetManager, Camera& camera, PerformanceLevel level, ArenaAllocator& allocator, uint32_t maxEntites) 
        : System(registry, allocator, level, maxEntites), m_AssetManager(assetManager), m_Camera(camera) {
            m_sceneShader = std::make_unique<Shader>("assets/shaders/main.vert", "assets/shaders/main.frag");
            m_shadowShader = std::make_unique<Shader>("assets/shaders/shadow_map.vert", "assets/shaders/shadow_map.frag");
            // Render-specific storage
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
            // Matching entites storage
            m_renderEntitesStorageID = m_Allocator.createArena(sizeof(Entity) * maxEntites, ArenaLifetime::Frame);
            // Lights storage   
            m_lightEntitesStorageID = m_Allocator.createArena(sizeof(Entity) * 10, ArenaLifetime::Frame);
};

void RenderSystem::render(Renderer& m_Renderer, int screenWidth, int screenHeight) {
    if (screenWidth <= 0 || screenHeight <= 0) {
        Log::Fatal("Somehow the Window is 0 by 0, and I don't know how without it crashing before. But we do now");
        return;
    }
    rendererStats.drawCalls = 0;    
    //  ------- PASS 1 ------- 
    System::matchEntites<Light>(m_lightEntitesStorageID);
    auto& lightPool = m_Registry->getPool<Light>();
    bool mainLightExists = !m_Allocator.m_Arenas[m_lightEntitesStorageID].arena->empty();

    // Lights
    Light activeLight;
    if (mainLightExists) {
        uint32_t lightIndex = lightPool.m_denseIndexIDs[m_Allocator.m_Arenas[m_lightEntitesStorageID].arena->at<Entity>(0)];
        activeLight = lightPool.m_componentData[lightIndex];
    } else {
        activeLight.position = glm::vec3(5.0f, 10.0f, 5.0f);
        activeLight.color = glm::vec3(1.0f, 1.0f, 1.0f);
        activeLight.direction = glm::vec3(-0.2f, -1.0f, -0.3f);
        activeLight.intensity = 1.0f;
    }

    System::matchEntites<Transform, MeshRenderer>(m_renderEntitesStorageID);
    auto& meshRendererPool = m_Registry->getPool<MeshRenderer>();
    auto& transformPool = m_Registry->getPool<Transform>();

    m_Renderer.BeginShadowPass(activeLight, (*m_shadowShader));

    Entity* entites = reinterpret_cast<Entity*>(m_Allocator.m_Arenas[m_renderEntitesStorageID].arena->data());
    std::size_t count = m_Allocator.m_Arenas[m_renderEntitesStorageID].arena->offset() / sizeof(Entity);

    for (std::size_t i = 0; i < count; i++) {
        // Get individual entity
        Entity entity = entites[i];

        // Get data
        uint32_t transformIndex = transformPool.m_denseIndexIDs[entity];
        uint32_t meshRendererIndex = meshRendererPool.m_denseIndexIDs[entity];

        Transform& transform = transformPool.m_componentData[transformIndex];
        MeshRenderer& meshRenderer = meshRendererPool.m_componentData[meshRendererIndex];

        // Register model and retrieve mesh
        assetHash assetKey = m_AssetManager.registerModel(meshRenderer.modelFilePath);
        Mesh* mesh = m_AssetManager.getMesh(assetKey);

        // pass in parameters
        Renderer::ShadowPassParameters shadowParameters;
        shadowParameters.shadowShader = m_shadowShader.get();
        shadowParameters.model = transform.getModelMatrix();
        shadowParameters.mesh = mesh;
        m_Renderer.SubmitShadow(shadowParameters);
    }

    m_Renderer.EndShadowPass();

    // ----- PASS 2 -----
    m_Renderer.BeginScenePass((*m_sceneShader), screenWidth, screenHeight);

    // View and Projection Matrices
    glm::mat4 view = m_Camera.getViewMatrix(); // View transform (camera space)
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)screenWidth / (float)screenHeight, 0.1f, 100.0f); // Perspective projection
    glm::vec3 camPos = m_Camera.getPosition();                        // ^ aspect ratio calculation ^

    // Textures
    auto& texturePool = m_Registry->getPool<TextureComponent>();

    for (std::size_t i = 0; i < count; i++) {
        Entity entity = entites[i];
        Renderer::MainPassParameters sceneParameters;

        // Gets pools and checks if texture exists
        uint32_t transformIndex = transformPool.m_denseIndexIDs[entity];
        uint32_t meshRendererIndex = meshRendererPool.m_denseIndexIDs[entity];

        if (m_Registry->hasComponent<TextureComponent>(entity)) {
            uint32_t textureIndex = texturePool.m_denseIndexIDs[entity];
            TextureComponent& textureData = texturePool.m_componentData[textureIndex];
            assetHash textureKey = m_AssetManager.registerTexture(textureData.textureFilePath);
            Texture* texture = m_AssetManager.getTexture(textureKey);
            sceneParameters.texture = texture;
        }

        Transform& transform = transformPool.m_componentData[transformIndex];
        MeshRenderer& meshRenderer = meshRendererPool.m_componentData[meshRendererIndex];

        assetHash assetKey = m_AssetManager.registerModel(meshRenderer.modelFilePath);
        Mesh* mesh = m_AssetManager.getMesh(assetKey);

        sceneParameters.mesh = mesh;
        sceneParameters.shader = m_sceneShader.get();
        sceneParameters.model = transform.getModelMatrix();
        sceneParameters.view = view;
        sceneParameters.projection = projection;
        sceneParameters.viewPos = camPos;
        sceneParameters.light = activeLight;

        m_Renderer.Submit(sceneParameters);
    }
}