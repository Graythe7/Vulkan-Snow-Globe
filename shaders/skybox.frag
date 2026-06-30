#version 450

layout(location = 0) in vec3 fragWorldPos;

layout(set = 1, binding = 0) uniform sampler2D equirectangularMap;

layout(location = 0) out vec4 outColor;

// Constant for 1/2pi and 1/pi
const vec2 invAtan = vec2(0.1591, 0.3183);

// Converts a 3D direction vector to UV coordinates for an equirectangular map
vec2 toEquirectangular(vec3 dir) {
    vec2 uv = vec2(atan(dir.z, dir.x), asin(dir.y));
    uv *= invAtan;
    uv += 0.5;
    return uv;
}

void main() {
    // Get UV coordinates for the current fragment
    vec2 uv = toEquirectangular(normalize(fragWorldPos));
    
    // Sample the sky texture
    outColor = texture(equirectangularMap, uv);
}
