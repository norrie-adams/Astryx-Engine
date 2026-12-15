#include <glad/glad.h>
#include "rendering/Mesh.hpp"

Mesh::Mesh(float *vertices, unsigned int vertexCount) {
    count = vertexCount / 8;
    glCreateBuffers(1, &VBO);
    glNamedBufferStorage(VBO, vertexCount * sizeof(float), vertices, 0);
}

void Mesh::draw() {
    // Unused
}