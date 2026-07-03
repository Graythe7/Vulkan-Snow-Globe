#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec4 inColor;

layout(location = 0) out vec4 fragColor;

layout(std140, set = 0, binding = 0) uniform GlobalUbo {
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

void main() {
    gl_Position = ubo.projection * ubo.view * vec4(inPosition, 1.0);
    gl_PointSize = 2.5;
    fragColor = inColor;
}
