#pragma once

#include <glm/glm.hpp>

namespace rtg {
// Note: Must match the UBO struct in the shader
struct GlobalUbo {
  glm::mat4 projection{1.f};
  glm::mat4 view{1.f};
  glm::vec4 ambientLightColor{1.f, 1.f, 1.f, .02f};  // w is intensity
  glm::vec3 lightPosition{0.f, -150.f, 0.f}; // Position for visualization
  alignas(16) glm::vec3 lightDirection{0.f, -1.f, 0.f}; // Direction for lighting
  alignas(16) glm::vec4 lightColor{1.f};  // w is light intensity
};
} // namespace rtg