#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec2 fragTexCoord;
layout(location = 3) in vec3 fragPosWorld;

layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    vec3 sunPosition;
    vec3 sunDirection;
    vec4 sunColor;
    vec3 moonPosition;
    vec3 moonDirection;
    vec4 moonColor;
    float sunScale;
    float moonScale;
} ubo;

layout(set = 1, binding = 0) uniform sampler2D texSampler;

void main() {
    vec3 surfaceNormal = normalize(fragNormal);
    vec3 toSun = -ubo.sunDirection;
    vec3 toMoon = -ubo.moonDirection;

    float sunDiffuse = max(dot(surfaceNormal, toSun), 0.0);
    float moonDiffuse = max(dot(surfaceNormal, toMoon), 0.0);

    // Combine ambient, sun, and moon lighting
    vec3 lightColor = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
    lightColor += ubo.sunColor.xyz * ubo.sunColor.w * sunDiffuse;
    lightColor += ubo.moonColor.xyz * ubo.moonColor.w * moonDiffuse;

    // Sample the texture color
    vec3 textureColor = texture(texSampler, fragTexCoord).rgb;

    // Modulate the lighting by the texture color
    outColor = vec4(lightColor * textureColor, 1.0);
}
