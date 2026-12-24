#include <glad/glad.h>
#include "rendering/Mesh.hpp"

Mesh::Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount) {
    count = vertexCount / 8;
    glCreateBuffers(1, &VBO);
    glNamedBufferStorage(VBO, vertexCount * sizeof(float), vertices, 0);

    glCreateBuffers(1, &EBO);
    glNamedBufferStorage(EBO, sizeof(unsigned int), indices, 0);
}

Mesh::~Mesh() {
    GLuint buffers[2] = {VBO, EBO};
    glDeleteBuffers(2, buffers);
}

void Mesh::draw() {
    // Unused
}