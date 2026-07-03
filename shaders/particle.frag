#version 450

layout(location = 0) in vec4 fragColor;

layout(location = 0) out vec4 outColor;

void main() {
    // Create a circular shape for the particle
    if (length(gl_PointCoord - vec2(0.5)) > 0.5) {
        discard;
    }
    outColor = fragColor;
}
