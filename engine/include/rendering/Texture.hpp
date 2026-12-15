#pragma once
#include <string>
#include <unordered_map>

class Texture
{
public:
    Texture(const std::string &path);

    ~Texture();

    void bind();

    int width = 0;
    int height = 0;
    int nrChannels = 0;

private:
    unsigned int ID;
    std::unordered_map<GLuint, GLuint64> m_textureHandles;
};