#include <glad/glad.h>
#include "rendering/Texture.hpp"
#include "asset/TextureLoader.hpp"
#include "core/Log.hpp"
#include "stb/stb_image.h"
#include <string>
#include <cmath>
#include <algorithm>

Texture::Texture(const std::string &filePath) {
    glCreateTextures(GL_TEXTURE_2D, 1, &ID);
    unsigned char* pixelData = AssetLoader::loadTexture(filePath, width, height, nrChannels);

    if (pixelData) {
        GLenum internalFormat = GL_RGB8;
        GLenum dataFormat = GL_RGB;

        if (nrChannels == 1) {
            internalFormat = GL_R8;
            dataFormat = GL_RED;
        } else if (nrChannels == 3) {
            internalFormat = GL_RGB8;
            dataFormat = GL_RGB;
        } else if (nrChannels == 4) {
            internalFormat = GL_RGBA8;
            dataFormat = GL_RGBA;
        }

        // Allocate immutable storage
        GLsizei levels = static_cast<GLsizei>(std::floor(std::log2(std::max(width, height)))) + 1;
        glTextureStorage2D(ID, levels, internalFormat, width, height);

        // Upload base image to mip level 0 
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTextureSubImage2D(ID, 0, 0, 0, width, height, dataFormat, GL_UNSIGNED_BYTE, pixelData);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

        // Generate mipmaps set DSA texture parameters  
        glGenerateTextureMipmap(ID);
        glTextureParameteri(ID, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTextureParameteri(ID, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(ID, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(ID, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // Locks texture state
        gl46handle = glGetTextureHandleARB(ID);
        glMakeTextureHandleResidentARB(gl46handle);

    } else {
        Log::Error("Failed to load texture at path: ", filePath);
    }

    stbi_image_free(pixelData);
}

Texture::~Texture() {
    if (gl46handle != 0) {
        glMakeTextureHandleNonResidentARB(gl46handle);
    }
    glDeleteTextures(1, &ID);
}

void Texture::bind() {
    // Unused 
}
