#version 450

vec2 positions[3] = vec2[](
  vec2(0.0, -0.5),
  vec2(0.5, 0.5),
  vec2(-0.5, 0.5)
);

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

    gl_Position = vec4(positions[gl_VertexIndex], 0.0, 1.0);

    // Correct Matrix Order: ViewProjection * ModelMatrix * Position
    
    //gl_Position = push.viewProj * push.modelMatrix * vec4(position, 1.0);
    //fragColor = color; 
}