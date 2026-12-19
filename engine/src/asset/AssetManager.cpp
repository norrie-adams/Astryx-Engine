#include "asset/AssetManager.hpp"
#include "asset/ModelLoader.hpp"
#include "scene/Registry.hpp"
#include "core/Log.hpp"
#include "rendering/Mesh.hpp"
#include "ecs/components/MeshRenderer.hpp"
#include "ecs/components/TextureComponent.hpp"
#include "asset/TextureLoader.hpp"
#include "rendering/Texture.hpp"
#include <functional>
#include <cstdint>
#include <memory>

// 64-bit FNV-1a constants
constexpr uint64_t FNV_OFFSET_BASIS = 14695981039346656037ULL;
constexpr uint64_t FNV_PRIME = 1099511628211ULL;

constexpr uint64_t AssetManager::hashAsset(const char* str) {
    if (!str) return 0; 

    uint64_t hash = FNV_OFFSET_BASIS;

    while (*str) {
        hash ^= static_cast<uint8_t>(*str);
        hash *= FNV_PRIME;
        str++;
    }

    return hash;
}

assetHash AssetManager::registerModel(std::string &filePath) {
    assetHash assetHash = hashAsset(filePath.c_str());

    auto it = m_Models.find(assetHash);
    if (it != m_Models.end()) {
        return assetHash;
    };

    m_modelFilePaths[assetHash] = filePath;

    m_Allocator.resetArena(modelDataArenaID);
    AssetLoader::ModelData model = AssetLoader::loadModel(filePath, m_Allocator, modelDataArenaID);
    float* modelData = AssetLoader::buildMeshData(model, m_Allocator, modelDataArenaID);
    m_Models[assetHash] = std::make_unique<Mesh>(modelData, static_cast<int>(model.vertexCount * 8), model.indices, static_cast<unsigned int>(model.indexCount));
    m_Allocator.resetArena(modelDataArenaID);

    return assetHash;
};

assetHash AssetManager::registerTexture(std::string filePath) {
    assetHash textureHash = hashAsset(filePath.c_str());
    
    auto it = m_Textures.find(textureHash);
    if (it != m_Textures.end()) {
        return textureHash;
    }

    m_textureFilePaths[textureHash] = filePath;
    m_Textures[textureHash] = std::make_unique<Texture>(filePath);

    return textureHash;
}


Mesh* AssetManager::getMesh(assetHash hash) {
    auto it = m_Models.find(hash);
    if (it != m_Models.end()) {
        return it->second.get();
    }
    return nullptr;
};

Texture* AssetManager::getTexture(assetHash hash) {
    auto it = m_Textures.find(hash);
    if (it != m_Textures.end()) {
        return it->second.get();
    }
    return nullptr;
}

bool AssetManager::init(std::shared_ptr<Registry> m_Registry) {
    auto& meshRendererPool = m_Registry->getPool<MeshRenderer>();
    auto& texturePool = m_Registry->getPool<TextureComponent>();

    modelDataArenaID = m_Allocator.createArena(128 * 1024 * 1024, ArenaLifetime::Scene);

    // Meshes
    for (std::size_t i = 0; i < meshRendererPool.size(); i++) {
        auto& component = meshRendererPool.m_componentData[i];
        if (meshRendererPool.size() == 0) {
            Log::Warn("No entites have a MeshRenderer component. Will not render anything");
            // Will eventually set to default scene
            return false;
        }
        assetHash modelHash = registerModel(component.modelFilePath);
    };

    // Textures
    for (std::size_t i = 0; i < meshRendererPool.size(); i++) {
        auto& component = texturePool.m_componentData[i];
        if (texturePool.size() == 0) {
            Log::Warn("No entites have a texture compoent. No texture will be drawn");
            return false;
        }
        assetHash textureHash = registerTexture(component.textureFilePath);
    }
    return true;
}