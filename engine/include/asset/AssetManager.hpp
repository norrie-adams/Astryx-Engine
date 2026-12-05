#pragma once
#include <unordered_map>
#include <memory>
#include <cstdint>
#include <string>
#include <memory>
#include "rendering/Mesh.hpp"
#include "scene/Registry.hpp"
#include "TextureLoader.hpp"
#include "rendering/Texture.hpp"
#include "memory/ArenaAllocator.hpp"

using assetHash = uint64_t;

class AssetManager {
    private:
        std::shared_ptr<Registry> m_Registry;
        ArenaAllocator& m_Allocator;

    public:
    ArenaID modelDataArenaID;
    AssetManager(ArenaAllocator& allocator) : m_Allocator(allocator) {};
    // Storage Components
    std::unordered_map<assetHash, std::unique_ptr<Mesh>> m_Models;
    std::unordered_map<assetHash, std::unique_ptr<Texture>> m_Textures;
    // File Paths
    std::unordered_map<assetHash, std::string> m_modelFilePaths;
    std::unordered_map<assetHash, std::string> m_textureFilePaths;

    constexpr assetHash hashAsset(const char* str);
    assetHash registerModel(std::string &filepath);
    Mesh* getMesh(assetHash hash);
    Texture* getTexture(assetHash hash);
    assetHash registerTexture(std::string filePath);
    bool init(std::shared_ptr<Registry> m_Registry); 
};

extern std::shared_ptr<AssetManager> g_AssetManager;