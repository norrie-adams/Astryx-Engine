#version 460 core

layout (location = 0) in vec3 aPos;

struct gl46_SSBOObject {
    mat4  model;
    vec4  fallbackColor;
    uvec2 textureHandle; // 64-bit uint64_t is represented as uvec2
    uint  useTexture;
    uint  padding;
};

layout (std430, binding = 0) readonly buffer ObjectBuffer {
    gl46_SSBOObject objects[];
};

uniform mat4 m_lightSpaceMatrix;

void main() {
    mat4 model = objects[gl_BaseInstance].model;
    gl_Position = m_lightSpaceMatrix * model * vec4(aPos, 1.0);
}
