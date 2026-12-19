#pragma once
#include <glad/glad.h>

class Mesh
{
public:
    Mesh(float *vertices, unsigned int vertexCount, unsigned int *indices, unsigned int indexCount);
    void draw();

private:
    GLuint VAO, VBO, EBO;
    GLuint count;
};