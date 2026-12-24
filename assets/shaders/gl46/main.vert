#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;

struct gl46_SSBOObject {
    mat4  model;
    vec4  fallbackColor;
    uvec2 textureHandle;
    uint  useTexture;
    uint  padding;
};

layout (std430, binding = 0) readonly buffer ObjectBuffer {
    gl46_SSBOObject objects[];
};

out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;
out vec4 FragPosLightSpace;
flat out uint vObjectIndex; // Passes gl_BaseInstance to main.frag

uniform mat4 view;
uniform mat4 projection;
uniform mat4 m_lightSpaceMatrix;

void main() {
    vObjectIndex = gl_BaseInstance;
    mat4 model = objects[gl_BaseInstance].model;

    TexCoord = aTexCoord;
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    FragPosLightSpace = m_lightSpaceMatrix * vec4(FragPos, 1.0);

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
