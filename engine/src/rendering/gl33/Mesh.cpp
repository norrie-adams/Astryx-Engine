// Mesh
//
// Represents a GPU-uploaded vertex buffer for rendering geometry.
//
// Data Layout:
// - Interleaved vertex format: [x, y, z, u, v]
// - Attribute 0: position (vec3)
// - Attribute 1: texture coordinates (vec2)
//
// Implementation:
// - Uses VBO to store vertex data in GPU memory
// - Uses VAO to define vertex attribute layout
// - No index buffer (non-indexed rendering)
//
// Notes:
// - Mesh is static after creation (no CPU-side updates)
// - Rendered using GL_TRIANGLES
// - Assumes external renderer handles shader binding

#include "rendering/Mesh.hpp"
#include "stats/renderer/RendererStats.hpp"

// Creates GPU buffers and uploads vertex data
Mesh::Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount)
{
    // Each vertex = 8 floats: 3 position + 2 UV + 3 Normal
    count = indexCount;

    // Create VAO and VBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Upload Vertex Data 
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * sizeof(float), vertices, GL_STATIC_DRAW);

    // Upload indice data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    GLsizei stride = 8 * sizeof(float);

    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
    glEnableVertexAttribArray(0);

    // Texture coordinate attribute (location 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2); 
}

Mesh::~Mesh() {
    GLuint buffers[] = {VBO, EBO};
    glDeleteBuffers(2, buffers);
    glDeleteVertexArrays(1, &VAO);
}

// Renders mesh using triangles
void Mesh::draw()
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, 0);
    rendererStats.drawCalls++;
}