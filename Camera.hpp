#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace rtg {

class GameObject;  // Forward Declaration

class Camera final {
public:

    void setOrthographicProjection(
        float left, float right, float top, float bottom, float near, float far);
    
    void setPerspectiveProjection(float fovy, float aspect, float near, float far);

    void setViewDirection(
        const glm::vec3& position, const glm::vec3& direction, const glm::vec3& up = glm::vec3{ 0.f, -1.f, 0.f });

    void setViewTarget(
        const glm::vec3& position, const glm::vec3& target, const glm::vec3& up = glm::vec3{0.f, -1.f, 0.f});
    
    void setViewYXZ(const glm::vec3& position, const glm::vec3& rotation);

    void setViewGlobe(const glm::vec3& globePosition, float globeRadius);
    void setViewCloseUp(const GameObject& target, const glm::vec3& offset = {0.f, -2.f, -5.f});

    const glm::mat4& getProjection() const { return projectionMatrix; }
    const glm::mat4& getView() const { return viewMatrix; }
    const glm::vec3& getPosition() const { return position; }

private:
    glm::mat4 projectionMatrix{1.f};
    glm::mat4 viewMatrix{1.f};
    glm::vec3 position{0.f};
};
} // namespace rtg