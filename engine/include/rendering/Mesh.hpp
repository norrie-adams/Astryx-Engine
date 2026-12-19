#pragma once
#include <glad/glad.h>

class Mesh
{
public:
    Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount);
    ~Mesh();

    // Constructor
    // Prevents double deletion of GPU buffers
    Mesh(const Mesh&) = delete;
    Mesh& operator=(Mesh&) = delete;

    // Assigment
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw();

private:
    GLuint VAO, VBO, EBO;
    GLuint count;
};