#version 450

layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;

layout(location = 0) out vec3 fragColor;

// Push Constant block (max 128 bytes on most hardware)
layout(push_constant) uniform Push {
    mat4 transform; 
    // vec3 color; (We could also push color offsets here!)
} push;

void main() {
    // Multiply the incoming position by the transformation matrix!
    gl_Position = push.transform * vec4(position, 0.0, 1.0);
    fragColor = color;
}