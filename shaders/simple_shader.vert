#version 450

layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;

layout(push_constant) uniform Push {
    mat2 transform;
    vec2 offset;
    vec3 color;
} push;

/*
layout(location = 0) in vec3 position; 
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 viewProj;
} push;
*/

void main() {
    gl_Position = vec4(push.transform * position + push.offset, 0.0, 1.0);

    // Correct Matrix Order: ViewProjection * ModelMatrix * Position
    //gl_Position = push.viewProj * push.modelMatrix * vec4(position, 1.0);
}