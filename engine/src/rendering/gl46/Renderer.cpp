#include "rendering/Renderer.hpp"
#include "core/Settings.hpp"

void Renderer::registerTexture(GLuint id, GLuint64 handle) {
    m_gl46_textureHandles[id] = handle;
}

void Renderer::Init(uint32_t maxObjects, PerformanceLevel level) {
    glCreateVertexArrays(1, &m_gl46_VAO);

    switch (level) {
        case PerformanceLevel::Low:
            maxVertices = 500,000; // 16 mb
            maxIndices = 1,500,000; // 6mb
            break; 
        case PerformanceLevel::Medium:
            maxVertices = 1,000,000; // 32mb
            maxIndices = 3,000,000; // 12mb
            break;
        case PerformanceLevel::High:
            maxVertices = 2,000,000; // 64mb
            maxIndices = 6,000,000; // 24mb
            break;
        case PerformanceLevel::Ultra:
            maxVertices = 4,000,000; // 128mb
            maxIndices = 12,000,000; // 48 mb
            break;
    }

    glCreateBuffers(1, &m_gl46_ultraVBO);
    glNamedBufferStorage(m_gl46_ultraVBO, maxVertices * sizeof(float), nullptr, GL_DYNAMIC_STORAGE_BIT);

    glCreateBuffers(1, &m_gl46_ultraEBO);
    glNamedBufferStorage(m_gl46_ultraEBO, maxIndices * sizeof(unsigned int), nullptr, GL_DYNAMIC_STORAGE_BIT);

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
    glEnableVertexArrayAttrib(m_gl46_VAO, 0);
    glVertexArrayAttribFormat(m_gl46_VAO, 2, 3,GL_FLOAT, GL_FALSE, 5 * sizeof(float));
    glVertexArrayAttribBinding(m_gl46_VAO, 2, 0);

    // SSBO Creation and Binding
    glCreateBuffers(1, &m_gl46_objectSSBO);
    glNamedBufferStorage(m_gl46_objectSSBO, sizeof(gl46_SSBOObject) * maxObjects, nullptr, GL_DYNAMIC_STORAGE_BIT);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_gl46_objectSSBO);
}