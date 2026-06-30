#version 450

layout(location = 0) in vec3 position;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
} ubo;

layout(push_constant) uniform Push {
  mat4 modelMatrix;
  mat4 normalMatrix;
} push;


layout(location = 0) out vec3 fragWorldPos;

void main() {
    // Use a 3x3 matrix to remove the translation part from the view matrix
    mat4 view3x3 = mat4(mat3(ubo.view));
    vec4 clipPos = ubo.projection * view3x3 * push.modelMatrix * vec4(position, 1.0);

    // Set z to w to force depth to 1.0, making the skybox appear behind everything
    gl_Position = clipPos.xyww;
    fragWorldPos = position;
}
