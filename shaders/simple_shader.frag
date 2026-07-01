#version 450

layout (location = 0) in vec3 fragColor;
layout (location = 1) in vec3 fragPosWorld;
layout (location = 2) in vec3 fragNormalWorld;

layout (location = 0) out vec4 outColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is ambient intensity

    // Sun properties
    vec3 sunPosition;
    vec3 sunDirection;
    vec4 sunColor; // w is sun intensity

    // Moon properties
    vec3 moonPosition;
    vec3 moonDirection;
    vec4 moonColor; // w is moon intensity
} ubo;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

void main() {
    vec3 normal = normalize(fragNormalWorld);
    vec3 totalDiffuseLight = vec3(0.0);

    // Sun lighting
    vec3 directionToSun = -normalize(ubo.sunDirection); // Directional light, so direction is constant
    totalDiffuseLight += ubo.sunColor.xyz * ubo.sunColor.w * max(dot(normal, directionToSun), 0.0);

    // Moon lighting
    vec3 directionToMoon = -normalize(ubo.moonDirection); // Directional light
    totalDiffuseLight += ubo.moonColor.xyz * ubo.moonColor.w * max(dot(normal, directionToMoon), 0.0);

    vec3 ambientLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w; // Ambient light is global

    outColor = vec4((totalDiffuseLight + ambientLight) * fragColor, 1.0);
}