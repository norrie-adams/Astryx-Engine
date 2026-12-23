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

    GLuint64 gl46handle;

private:
    unsigned int ID;
};