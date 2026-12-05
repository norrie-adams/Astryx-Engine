#pragma once
#include <string>
#include <cstdlib>
#include "memory/ArenaAllocator.hpp"
#include <assimp/scene.h>      
#include <assimp/mesh.h>       
#include <assimp/Importer.hpp> 

#define ASSIMP_FLAGS (aiProcess_Triangulate | aiProcess_JoinIdenticalVertices | aiProcess_FlipUVs | aiProcess_GenSmoothNormals)

namespace AssetLoader {

struct Vertex {
    float x, y, z;
};

struct Normal {
    float nx, ny, nz; 
};

struct TexCoord {
    float u, v;
};

// Index of the data in the flat array
struct IndexGroup {
    unsigned int vIdx; // Position
    unsigned int vtIdx; // Texture
};

struct Face {
    IndexGroup c1;
    IndexGroup c2;
    IndexGroup c3;
};

// Full Model Data
struct ModelData {
    Vertex* vertices;
    Normal* normals;    
    TexCoord* texCoords;
    Face* faces;
    ArenaID modelDataArenaID;
    std::size_t faceCount;
};

ModelData loadModel(const std::string &filename, ArenaAllocator& allocator, ArenaID id);
void processNode(aiNode* node, const aiScene* scene, ModelData& data, unsigned int& vertexOffset);
void processMesh(aiMesh* mesh, const aiScene* scene, ModelData& data, unsigned int& vertexOffset);
float* buildMeshData(const ModelData& data, ArenaAllocator& allocator, ArenaID id);

}