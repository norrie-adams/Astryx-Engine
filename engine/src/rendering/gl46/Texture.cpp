#include <glad/glad.h>
#include "rendering/Texture.hpp"
#include "asset/TextureLoader.hpp"
#include "core/Log.hpp"
#include "stb/stb_image.h"
#include <string>

Texture::Texture(const std::string &filePath) {
    glCreateTextures(GL_TEXTURE_2D, 1, &ID);
    unsigned char* pixelData = AssetLoader::loadTexture(filePath, width, height, nrChannels);

    if (pixelData) {

    } else {
        Log::Error("Failed to load texture at path: ", filePath);
    }
    
    stbi_image_free(pixelData);
}
