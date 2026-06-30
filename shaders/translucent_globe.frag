#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(location = 2) in vec3 fragNormal;
layout(location = 3) in vec3 fragPosWorld;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    vec3 lightPosition;
    vec4 lightColor;      // w is intensity
} ubo;

layout(set = 1, binding = 0) uniform sampler2D texSampler;

layout(location = 0) out vec4 outColor;

void main() {
    vec3 diffuseColor = texture(texSampler, fragTexCoord).rgb;

    // Ambient light
    vec3 ambient = ubo.ambientLightColor.rgb * ubo.ambientLightColor.a;

    // Diffuse light
    vec3 normal = normalize(fragNormal);
    vec3 lightDirection = normalize(ubo.lightPosition - fragPosWorld);
    float diff = max(dot(normal, lightDirection), 0.0);
    vec3 diffuse = diff * ubo.lightColor.rgb;

    // Specular light for a glassy/shiny effect
    vec3 cameraPos = inverse(ubo.view)[3].xyz;
    vec3 viewDir = normalize(cameraPos - fragPosWorld);
    vec3 halfwayDir = normalize(lightDirection + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 128.0); // High shininess for a glass-like highlight
    vec3 specular = spec * ubo.lightColor.rgb * 0.5; // Specular intensity at 50%

    vec3 finalColor = (ambient + diffuse) * diffuseColor + specular;

    // Apply translucency
    float alpha = 0.3; // 30% opaque

    outColor = vec4(finalColor, alpha);
}
