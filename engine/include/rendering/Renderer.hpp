#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <unordered_map>
#include "Mesh.hpp"
#include "ecs/components/Light.hpp"
#include "Texture.hpp"

class Shader;
class Light;

class Renderer {
public:
    struct ShadowPassParameters {
        Shader* shadowShader = nullptr;
        glm::mat4 model;
        Mesh* mesh = nullptr;
    };
    struct MainPassParameters {
        Mesh* mesh = nullptr;
        Shader* shader = nullptr;
        Texture* texture = nullptr;
        glm::mat4 model;
        glm::mat4 view;
        glm::mat4 projection;
        glm::vec3 viewPos;
        Light light;
    };

    void registerTexture(GLuint id, GLuint64 handle);

    void CreateShadowMap();

    void Init();

    void BeginShadowPass(Light &light, Shader &shader);

    void SubmitShadow(ShadowPassParameters shadowPassParameters);

    void EndShadowPass();

    void BindShadowMap(Shader &shader);

    void BeginScenePass(Shader &shader, int screenWidth, int screenHeight);

    void Submit(MainPassParameters);

private:
    GLuint m_depthMapFBO;
    GLuint m_depthMap;
    glm::mat4 m_lightSpaceMatrix;
    std::unordered_map<GLuint, GLuint64> m_textureHandles;

    const unsigned int m_SHADOW_WIDTH = 2048, m_SHADOW_HEIGHT = 2048;
};