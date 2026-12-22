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

class Renderer;

class AssetManager {
    private:
        std::shared_ptr<Registry> m_Registry;
        ArenaAllocator& m_Allocator;
        Renderer& m_Renderer;

    public:
    ArenaID modelDataArenaID;
    AssetManager(ArenaAllocator& allocator, Renderer& renderer) : m_Allocator(allocator), m_Renderer(renderer) {};
    // Storage Components
    std::unordered_map<assetHash, std::unique_ptr<Mesh>> m_gl33Models;
    std::unordered_map<assetHash, gl46_MeshHandle> m_gl46Models;
    std::unordered_map<assetHash, std::unique_ptr<Texture>> m_Textures;
    // File Paths
    std::unordered_map<assetHash, std::string> m_modelFilePaths;
    std::unordered_map<assetHash, std::string> m_textureFilePaths;

    constexpr assetHash hashAsset(const char* str);
    assetHash registerModel(std::string &filepath);
    #ifdef ASTRYX_USE_OPENGL_46
        gl46_MeshHandle* getMesh(assetHash hash);
    #else
        Mesh* getMesh(assetHash hash);
    #endif

    Texture* getTexture(assetHash hash);
    assetHash registerTexture(std::string filePath);
    bool init(std::shared_ptr<Registry> m_Registry); 
};

extern std::shared_ptr<AssetManager> g_AssetManager;