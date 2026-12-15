#include "rendering/Renderer.hpp"

void Renderer::registerTexture(GLuint id, GLuint64 handle) {
    m_textureHandles[id] = handle;
}
