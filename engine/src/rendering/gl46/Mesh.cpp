#include <glad/glad.h>
#include "rendering/Mesh.hpp"

Mesh::Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount) {
    count = vertexCount / 8;
    glCreateBuffers(1, &VBO);
    glNamedBufferStorage(VBO, vertexCount * sizeof(float), vertices, 0);
}

Mesh::~Mesh() {
    GLuint buffers[2] = {VBO, EBO};
    glDeleteBuffers(2, buffers);
}

Mesh::Mesh(Mesh&& other) noexcept : VBO(other.VBO), EBO(other.EBO), count(other.count) {
    other.VBO = 0;
    other.EBO = 0;
    other.count = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        GLuint buffers[2] = {VBO, EBO};
        glDeleteBuffers(2, buffers);

        VBO = other.VBO;
        EBO = other.EBO;
        count = other.count;

        other.VBO = 0;
        other.EBO = 0;
        other.count = 0;
    }
}

void Mesh::draw() {
    // Unused
}