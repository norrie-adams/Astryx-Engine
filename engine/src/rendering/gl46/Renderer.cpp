#include "rendering/Renderer.hpp"
#include "core/Settings.hpp"
#include "stats/renderer/RendererStats.hpp"
#include "rendering/Shader.hpp"
#include "memory/ArenaAllocator.hpp"
#include <glm/gtc/matrix_transform.hpp>

void Renderer::registerTexture(GLuint id, GLuint64 handle) {
    m_gl46_textureHandles[id] = handle;
}

void Renderer::CreateShadowMap() {
    // Create and allocate immutable depth texture
    glCreateTextures(GL_TEXTURE_2D, 1, &m_depthMap);
    glTextureStorage2D(m_depthMap, 1, GL_DEPTH_COMPONENT24, m_SHADOW_WIDTH, m_SHADOW_HEIGHT);

    glTextureParameteri(m_depthMap, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(m_depthMap, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(m_depthMap, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTextureParameteri(m_depthMap, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTextureParameterfv(m_depthMap, GL_TEXTURE_BORDER_COLOR, borderColor);

    // Create framebuffer and attach depth texture 
    glCreateFramebuffers(1, &m_depthMapFBO);
    glNamedFramebufferTexture(m_depthMapFBO, GL_DEPTH_ATTACHMENT, m_depthMap, 0);

    // Disable color read/write buffers directly on the FBO
    glNamedFramebufferDrawBuffer(m_depthMapFBO, GL_NONE);
    glNamedFramebufferReadBuffer(m_depthMapFBO, GL_NONE);
}

void Renderer::Init(uint32_t maxObjects, PerformanceLevel level) {
    glCreateVertexArrays(1, &m_gl46_VAO);

    switch (level) {
        case PerformanceLevel::Low:
            maxVertices = 500'000;   // 16 MB
            maxIndices  = 1'500'000; // 6 MB
            break; 
        case PerformanceLevel::Medium:
            maxVertices = 1'000'000; // 32 MB
            maxIndices  = 3'000'000; // 12 MB
            break;
        case PerformanceLevel::High:
            maxVertices = 2'000'000; // 64 MB
            maxIndices  = 6'000'000; // 24 MB
            break;
        case PerformanceLevel::Ultra:
            maxVertices = 4'000'000; // 128 MB
            maxIndices  = 12'000'000; // 48 MB
            break;
    }

    glCreateBuffers(1, &m_gl46_ultraVBO);
    glNamedBufferStorage(m_gl46_ultraVBO, maxVertices * 8 * sizeof(float), nullptr, GL_DYNAMIC_STORAGE_BIT);

    glCreateBuffers(1, &m_gl46_ultraEBO);
    glNamedBufferStorage(m_gl46_ultraEBO, maxIndices * sizeof(unsigned int), nullptr, GL_DYNAMIC_STORAGE_BIT);

    glCreateBuffers(1, &m_gl46_indirectBuffer);
    glNamedBufferStorage(m_gl46_indirectBuffer, sizeof(DrawElementsIndirectCommand) * maxObjects, nullptr, GL_DYNAMIC_STORAGE_BIT);

    glVertexArrayVertexBuffer(m_gl46_VAO, 0, m_gl46_ultraVBO, 0, 8 * sizeof(float));
    glVertexArrayElementBuffer(m_gl46_VAO, m_gl46_ultraEBO);

    // Position attribute (position 0)
    glEnableVertexArrayAttrib(m_gl46_VAO, 0);
    glVertexArrayAttribFormat(m_gl46_VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m_gl46_VAO, 0, 0);

    // Texture coordinate attribute (position 1)
    glEnableVertexArrayAttrib(m_gl46_VAO, 1);
    glVertexArrayAttribFormat(m_gl46_VAO, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
    glVertexArrayAttribBinding(m_gl46_VAO, 1, 0);

    // Normal Index attribute (position 2)
    glEnableVertexArrayAttrib(m_gl46_VAO, 2);
    glVertexArrayAttribFormat(m_gl46_VAO, 2, 3,GL_FLOAT, GL_FALSE, 5 * sizeof(float));
    glVertexArrayAttribBinding(m_gl46_VAO, 2, 0);

    // SSBO Creation and Binding
    glCreateBuffers(1, &m_gl46_objectSSBO);
    glNamedBufferStorage(m_gl46_objectSSBO, sizeof(gl46_SSBOObject) * maxObjects, nullptr, GL_DYNAMIC_STORAGE_BIT);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_gl46_objectSSBO);

    glEnable(GL_DEPTH_TEST);
    CreateShadowMap();
}

void Renderer::uploadObjectData(ArenaID ssboObjectStorageID, ArenaID drawCommandsStroageID) {
    ssboArena = m_Allocator.m_Arenas[ssboObjectStorageID].arena.get();
    drawCmdsArena = m_Allocator.m_Arenas[drawCommandsStroageID].arena.get();
    glNamedBufferSubData(m_gl46_objectSSBO, 0, ssboArena->offset(), ssboArena->data());
    glNamedBufferSubData(m_gl46_indirectBuffer, 0, drawCmdsArena->offset(), drawCmdsArena->data());

    // Binds VAO and Indirect Buffer
    glBindVertexArray(m_gl46_VAO);
    glBindBuffer(GL_DRAW_INDIRECT_BUFFER, m_gl46_indirectBuffer);

    // Rebind base every frame to not get overwritten
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_gl46_objectSSBO);
    Log::Status("Uploading ", drawCmdsArena->offset() / sizeof(DrawElementsIndirectCommand), " commands, VBO offset: ", m_gl46_vertexOffset);
}

void Renderer::BeginShadowPass(Light &light, Shader &shader) {
    // Light Space Matrix Calculation
    float near_plane = 1.0f, far_plane = 60.0f;
    glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
    glm::mat4 lightView = glm::lookAt(light.position, glm::vec3(0.0f, 0.0f, -5.0f), glm::vec3( 0.0f, 1.0f, 0.0f));
    m_lightSpaceMatrix = lightProjection * lightView;

    glBindFramebuffer(GL_FRAMEBUFFER, m_depthMapFBO);
    glViewport(0, 0, m_SHADOW_WIDTH, m_SHADOW_HEIGHT);
    glClear(GL_DEPTH_BUFFER_BIT);

    shader.use();
    shader.setMat4("m_lightSpaceMatrix", m_lightSpaceMatrix);
}

void Renderer::SubmitShadow(Light& light, Shader& shader) {
    GLsizei cmdCount = static_cast<GLsizei>(drawCmdsArena->offset() / sizeof(DrawElementsIndirectCommand));
    if (cmdCount == 0) return;
    BeginShadowPass(light, shader);
    glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, nullptr, static_cast<GLsizei>(drawCmdsArena->offset() / sizeof(DrawElementsIndirectCommand)), 0);
    rendererStats.drawCalls++;
}

void Renderer::EndShadowPass() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::BindShadowMap(Shader &shader) {
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_depthMap);
    shader.setInt("shadowMap", 1);
}

void Renderer::BeginScenePass(Shader &shader, int screenWidth, int screenHeight) {
    glViewport(0, 0, screenWidth, screenHeight);
    glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    shader.use();
    shader.setMat4("m_lightSpaceMatrix", m_lightSpaceMatrix);
    BindShadowMap(shader);
}

void Renderer::Submit(Shader &shader, int screenWidth, int screenHeight, glm::mat4 view, glm::mat4 projection, glm::vec3 camPos, Light& light) {
    GLsizei cmdCount = static_cast<GLsizei>(drawCmdsArena->offset() / sizeof(DrawElementsIndirectCommand));
    if (cmdCount == 0) return;
    BeginScenePass(shader, screenWidth, screenHeight);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setVec3("viewPos", camPos);

    shader.setVec3("light.position", light.position);
    shader.setVec3("light.color", light.color);
    shader.setVec3("light.direction", light.direction);
    shader.setFloat("light.intensity", light.intensity);
    glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, nullptr, static_cast<GLsizei>(drawCmdsArena->offset() / sizeof(DrawElementsIndirectCommand)), 0);
    rendererStats.drawCalls++;
}