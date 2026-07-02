#version 450

layout(location = 0) in vec3 position;

layout(location = 0) out vec4 fragColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
  mat4 projection;
  mat4 view;
  vec4 ambientLightColor;

  vec3 sunPosition;
  vec3 sunDirection;
  vec4 sunColor;

  vec3 moonPosition;
  vec3 moonDirection;
  vec4 moonColor;

  float sunScale;
  float moonScale;
} ubo;

layout(push_constant) uniform Push {
  mat4 modelMatrix;
  vec4 color;
} push;

void main() {
  gl_Position = ubo.projection * ubo.view * push.modelMatrix * vec4(position, 1.0);
  fragColor = push.color;
}