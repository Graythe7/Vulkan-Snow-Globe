#version 450

layout(location = 0) in vec3 position; 
layout(location = 1) in vec3 color;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform Push {
    mat4 transform;
    vec3 color;
} push;

/*
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 viewProj;
} push;
*/

void main() {
    gl_Position = push.transform * vec4(position, 1.0);
    fragColor = color;
    
    // Correct Matrix Order: ViewProjection * ModelMatrix * Position   
    //gl_Position = push.viewProj * push.modelMatrix * vec4(position, 1.0);
}