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

    #ifdef ASTRYX_USE_OPENGL_46
    GLuint64 gl46handle;
    #endif

private:
    unsigned int ID;
};