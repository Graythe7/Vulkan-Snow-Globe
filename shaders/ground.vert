#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec3 fragNormal;
layout(location = 2) out vec2 fragTexCoord;
layout(location = 3) out vec3 fragPosWorld;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor;
    vec3 sunPosition;
    vec3 sunDirection;
    vec4 sunColor;
    vec3 moonPosition;
    vec3 moonDirection;
    vec4 moonColor;
    float sunScale;
    float moonScale;
} ubo;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

void main() {
    vec4 posWorld = push.modelMatrix * vec4(position, 1.0);
    fragPosWorld = posWorld.xyz;
    gl_Position = ubo.projection * ubo.view * posWorld;
    
    // Pass through to fragment shader
    fragColor = color;
    fragNormal = normalize(mat3(push.normalMatrix) * normal);
    fragTexCoord = uv;
}