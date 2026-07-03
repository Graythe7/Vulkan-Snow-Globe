#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projectionMatrix;
    mat4 viewMatrix;
    vec3 lightPosition;
    vec3 lightColor;
    float ambientLight;
} ubo;

void main() {
    gl_Position = ubo.projectionMatrix * ubo.viewMatrix * push.modelMatrix * vec4(position, 1.0);

    // Perform lighting calculation in world space
    vec3 surfaceNormal = normalize(vec3(push.normalMatrix * vec4(normal, 0.0)));
    vec3 worldPos = vec3(push.modelMatrix * vec4(position, 1.0));
    vec3 directionToLightVec = ubo.lightPosition - worldPos;

    // Attenuation based on inverse square law
    float attenuation = 1.0 / dot(directionToLightVec, directionToLightVec);

    // Lambertian diffuse
    vec3 directionToLight = normalize(directionToLightVec);
    float diffuseIntensity = max(dot(surfaceNormal, directionToLight), 0.0);
    vec3 diffuse = ubo.lightColor * diffuseIntensity;

    // Final color for the vertex
    vec3 light = (ubo.ambientLight * ubo.lightColor + diffuse) * attenuation;
    fragColor = light * color;
}