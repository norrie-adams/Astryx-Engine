// ModelLoader
//
// A loader that uses Assimp to load a file and pass the meshData to OpenGL
//
// Pipeline:
// 1. Reads file from the disk
// 2. Recursively traverses the Assimp node hierarchy
// 3. Extracts mesh data (vertices, UVs, faces) into ModelData
// 4. Converts ModelData into a GPU-ready meshData vector

#include "asset/ModelLoader.hpp"
#include "core/Log.hpp"
#include <string>
#include <vector>
#include <cstdlib>
#include "memory/ArenaAllocator.hpp"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace AssetLoader {
// ronan was here too
void processNode(aiNode* node, const aiScene* scene, ModelData& data, unsigned int& vertexOffset);
void processMesh(aiMesh* mesh, const aiScene* scene, ModelData& data, unsigned int& vertexOffset);

void countNode(const aiNode* node, const aiScene* scene, std::size_t& vertexCapacity, std::size_t& faceCapacity) {
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        vertexCapacity += mesh->mNumVertices;

        for (unsigned int j = 0; j < mesh->mNumFaces; j++) {
            if (mesh->mFaces[j].mNumIndices == 3) {
                faceCapacity++;
            }
        }
    }

    for (unsigned int i = 0; i < node->mNumChildren; ++i) {
        countNode(node->mChildren[i], scene, vertexCapacity, faceCapacity);
    }//ronan was also here
}

ModelData loadModel(const std::string &filename, ArenaAllocator& allocator, ArenaID id) {

    ModelData data;
    Assimp::Importer importer;
    
    // ASSIMP_FLAGS is visible here from ModelLoader.hpp
    const aiScene* scene = importer.ReadFile(filename, ASSIMP_FLAGS);
    
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        Log::Error("Failed to load model: ", filename, "Assimp Error: ", importer.GetErrorString());
        return data;
    }
    
    std::size_t vertexCapacity = 0;
    std::size_t faceCapacity = 0;
    countNode(scene->mRootNode, scene, vertexCapacity, faceCapacity);

    data.vertexCount = vertexCapacity;
    data.indexCount = 0;

    data.vertices = static_cast<Vertex*>(allocator.m_Arenas[id].arena->allocate(sizeof(Vertex) * vertexCapacity, alignof(Vertex)));
    data.normals = static_cast<Normal*>(allocator.m_Arenas[id].arena->allocate(sizeof(Normal) * vertexCapacity, alignof(Normal)));
    data.texCoords = static_cast<TexCoord*>(allocator.m_Arenas[id].arena->allocate(sizeof(TexCoord) * vertexCapacity, alignof(TexCoord)));
    data.indices = static_cast<unsigned int*>(allocator.m_Arenas[id].arena->allocate(sizeof(unsigned int) * (faceCapacity * 3), alignof(unsigned int)));

    unsigned int vertexOffset = 0;
    processNode(scene->mRootNode, scene, data, vertexOffset);
    
    return data;
}

void processNode(aiNode* node, const aiScene* scene, ModelData& data, unsigned int& vertexOffset) {
    // Process meshes attached to this node
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        processMesh(mesh, scene, data, vertexOffset);
    }
    
    // Recursively process children nodes
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene, data, vertexOffset);
    }
}

void processMesh(aiMesh* mesh, const aiScene* scene, ModelData& data, unsigned int& vertexOffset) {
    // Single loop optimization for data cache locality
    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        const std::size_t index = vertexOffset + i;
        // Positions
        data.vertices[index] = {
            mesh->mVertices[i].x, 
            mesh->mVertices[i].y, 
            mesh->mVertices[i].z
        };
        
        // Normals
        if (mesh->HasNormals()) {
            data.normals[index] = Normal{
                mesh->mNormals[i].x, 
                mesh->mNormals[i].y, 
                mesh->mNormals[i].z
            };
        } else {
            data.normals[index] = Normal{
                0.0f, 
                1.0f, 
                0.0f
            }; // ronan was here
        }
        
        // UV Texture Coordinates (Channel 0)
        if (mesh->mTextureCoords[0]) {
            data.texCoords[index] = TexCoord{
                mesh->mTextureCoords[0][i].x, 
                mesh->mTextureCoords[0][i].y
            };
        } else {
            data.texCoords[index] = TexCoord{
                0.0f, 
                0.0f
            };
        }
    }
    
    // Process faces with the absolute global index offset offset applied
    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        
        if (face.mNumIndices == 3) {
            data.indices[data.indexCount++] = face.mIndices[0] + vertexOffset;
            data.indices[data.indexCount++] = face.mIndices[1] + vertexOffset;
            data.indices[data.indexCount++] = face.mIndices[2] + vertexOffset;
        }

    }
    
    // Cascade vertex offset forward for multi-mesh objects
    vertexOffset += mesh->mNumVertices;
}

float* buildMeshData(const ModelData& data, ArenaAllocator& allocator, ArenaID id) {
    constexpr std::size_t floatsPerVertex = 8;
    const std::size_t floatCount = data.vertexCount * floatsPerVertex;

    if (floatCount == 0) {
        return nullptr;
    }

    auto* meshData = static_cast<float*>(
        allocator.m_Arenas[id].arena->allocate(floatCount * sizeof(float), alignof(float)));

    std::size_t outputIndex = 0;
    for (std::size_t i = 0; i < data.vertexCount; i++) {
        meshData[outputIndex++] = data.vertices[i].x;
        meshData[outputIndex++] = data.vertices[i].y;
        meshData[outputIndex++] = data.vertices[i].z;
        meshData[outputIndex++] = data.texCoords[i].u;
        meshData[outputIndex++] = data.texCoords[i].v;
        meshData[outputIndex++] = data.normals[i].nx;
        meshData[outputIndex++] = data.normals[i].ny;
        meshData[outputIndex++] = data.normals[i].nz;
    }

    return meshData;
}

} // namespace AssetLoader
