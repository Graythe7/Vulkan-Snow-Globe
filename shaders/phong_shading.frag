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
    vec3 viewDir = normalize(inverse(ubo.view)[3].xyz - fragPosWorld);

    // Ambient lighting
    vec3 ambientLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;

    // Sun lighting
    vec3 directionToSun = -normalize(ubo.sunDirection);
    float diffuseSun = max(dot(normal, directionToSun), 0.0);
    vec3 reflectSunDir = reflect(-directionToSun, normal);
    float specSun = pow(max(dot(viewDir, reflectSunDir), 0.0), 32.0); // 32.0 is shininess

    // Moon lighting
    vec3 directionToMoon = -normalize(ubo.moonDirection);
    float diffuseMoon = max(dot(normal, directionToMoon), 0.0);
    vec3 reflectMoonDir = reflect(-directionToMoon, normal);
    float specMoon = pow(max(dot(viewDir, reflectMoonDir), 0.0), 32.0);

    // Combine lighting components
    vec3 totalDiffuseLight = (ubo.sunColor.xyz * ubo.sunColor.w * diffuseSun) + (ubo.moonColor.xyz * ubo.moonColor.w * diffuseMoon);
    vec3 totalSpecularLight = (ubo.sunColor.xyz * ubo.sunColor.w * specSun * 0.5) + (ubo.moonColor.xyz * ubo.moonColor.w * specMoon * 0.5); // 0.5 is specular strength

    outColor = vec4((ambientLight + totalDiffuseLight) * fragColor + totalSpecularLight, 1.0);
}