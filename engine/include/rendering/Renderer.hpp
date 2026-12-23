#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <unordered_map>
#include "Mesh.hpp"
#include "ecs/components/Light.hpp"
#include "Texture.hpp"
#include "core/Settings.hpp"
#include "memory/ArenaAllocator.hpp"

class Shader;
class Light;

struct alignas(16) gl46_SSBOObject {
        glm::mat4 model;
        glm::vec4 fallbackColor;
        uint64_t textureHandle;
        uint32_t useTexture;
        uint32_t padding;
    };

struct DrawElementsIndirectCommand {
    unsigned int count;         // mesh.indexCount
    unsigned int instanceCount; // 1 (or more if instancing identical objects)
    unsigned int firstIndex;    // mesh.firstIndex
    int baseVertex;    // mesh.baseVertex
    unsigned int baseInstance;  // Index into gl46_SSBOObject SSBO
};

class Renderer {
friend class AssetManager;
public:
    struct ShadowPassParameters {
        Shader* shadowShader = nullptr;
        glm::mat4 model;
        Mesh* mesh = nullptr;
    };

    struct MainPassParameters {
        Mesh* mesh = nullptr;
        Shader* shader = nullptr;
        Texture* texture = nullptr;
        glm::mat4 model;
        glm::mat4 view;
        glm::mat4 projection;
        glm::vec3 viewPos;
        Light light;
    };

    Renderer(ArenaAllocator& allocator) : m_Allocator(allocator) {}

    void registerTexture(GLuint id, GLuint64 handle);

    void CreateShadowMap();

    void Init(uint32_t maxObjects);
    void Init(uint32_t maxObjects, PerformanceLevel level);

    void uploadObjectData(ArenaID ssboObjectStorageID, ArenaID drawCommandsStroageID);
    void BeginShadowPass(Light &light, Shader &shader);

    void SubmitShadow(ShadowPassParameters shadowPassParameters);
    void SubmitShadow(Light& light, Shader& shader);

    void EndShadowPass();

    void BindShadowMap(Shader &shader);

    void BeginScenePass(Shader &shader, int screenWidth, int screenHeight);

    void Submit(MainPassParameters);
    void Submit(Shader &shader, int screenWidth, int screenHeight, glm::mat4 view, glm::mat4 projection, glm::vec3 camPos, Light& light);

private:
    GLuint m_depthMapFBO;
    GLuint m_depthMap;

    GLuint m_gl46_VAO = 0;
    GLuint m_gl46_objectSSBO = 0;
    GLuint m_gl46_ultraVBO = 0;
    GLuint m_gl46_ultraEBO = 0;
    GLuint m_gl46_indirectBuffer = 0;
    unsigned int m_gl46_vertexOffset = 0;
    unsigned int m_gl46_indexOffset  = 0;

    Arena* ssboArena;
    Arena* drawCmdsArena;

    std::size_t maxVertices;
    std::size_t maxIndices;

    glm::mat4 m_lightSpaceMatrix;
    std::unordered_map<GLuint, GLuint64> m_gl46_textureHandles;

    ArenaAllocator& m_Allocator;

    const unsigned int m_SHADOW_WIDTH = 2048, m_SHADOW_HEIGHT = 2048;
};