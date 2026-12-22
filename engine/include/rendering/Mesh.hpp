#pragma once
#include <glad/glad.h>

struct gl46_MeshHandle {
    unsigned int indexCount = 0;
    unsigned int indexOffest = 0; // Starting EBO offset
    int vertexOffset = 0; // Starting VBO offset
};

class Mesh {
public:
    Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount);
    ~Mesh();

    // Prevents double deletion of GPU buffers
    Mesh(const Mesh&) = delete;
    Mesh& operator=(Mesh&) = delete;

    void draw();

private:
    GLuint VAO, VBO, EBO;
    GLuint count;
};