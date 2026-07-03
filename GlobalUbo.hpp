#pragma once

#include <glm/glm.hpp>

namespace rtg {
// Note: Must match the UBO struct in the shader
struct GlobalUbo {
  glm::mat4 projection{1.f};
  glm::mat4 view{1.f};
  glm::vec4 ambientLightColor{1.f, 1.f, 1.f, .02f};  // w is intensity

  // Sun properties
  glm::vec3 sunPosition;
  alignas(16) glm::vec3 sunDirection;
  alignas(16) glm::vec4 sunColor;

  // Moon properties
  glm::vec3 moonPosition;
  alignas(16) glm::vec3 moonDirection;
  alignas(16) glm::vec4 moonColor;

  float sunScale{20.f};
  float moonScale{5.f};
};
} // namespace rtg