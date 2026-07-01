#include "DayNightCycleSystem.hpp"
#include "GlobalUbo.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm> // for std::max, std::min
#include <iostream>

namespace rtg {

DayNightCycleSystem::DayNightCycleSystem() = default;

void DayNightCycleSystem::update(float frameTime, GlobalUbo& ubo) {
    m_timeOfDay += frameTime * m_timeSpeedFactor;

    const float timeInCycle = fmod(m_timeOfDay, m_cycleDuration);
    const float angle = (timeInCycle / m_cycleDuration) * glm::two_pi<float>();

    // The sun/moon direction rotates around the world's Z-axis.
    // This calculation assumes a Y-up world; the view matrix handles camera orientation.
    // angle = 0      -> noon (sun from above, -Y direction)
    // angle = PI/2   -> sunset (sun from west, +X direction)
    // angle = PI     -> midnight (moon from below, +Y direction)
    // angle = 3PI/2  -> sunrise (sun from east, -X direction)
    ubo.lightDirection = glm::normalize(glm::vec3(sin(angle), -cos(angle), -0.2f));

    // Position the light source object (sun/moon visualization) outside the globe
    const float globeRadius = 100.f; // As per lab description
    ubo.lightPosition = ubo.lightDirection * -(globeRadius + 300.f);

    // Day factor is 1.0 at noon and 0.0 at midnight
    const float dayFactor = glm::clamp(cos(angle), 0.0f, 1.0f);

    // Interpolate colors between sun and moon
    const glm::vec4 sunColor{1.0f, 0.95f, 0.8f, 1.0f};  // Bright, warm sun
    const glm::vec4 moonColor{0.6f, 0.8f, 1.0f, 0.05f}; // Dim, cool moon
    ubo.lightColor = glm::mix(moonColor, sunColor, dayFactor);

    // Adjust ambient light to be darker at night
    const float ambientIntensity = glm::mix(0.01f, 0.03f, dayFactor);
    ubo.ambientLightColor = {1.f, 1.f, 1.f, ambientIntensity};
}

void DayNightCycleSystem::increaseTimeSpeed(float factor) {
    m_timeSpeedFactor = std::min(m_timeSpeedFactor + factor, 10.0f);
    std::cout << "Time speed factor: " << m_timeSpeedFactor << std::endl;
}

void DayNightCycleSystem::decreaseTimeSpeed(float factor) {
    m_timeSpeedFactor = std::max(m_timeSpeedFactor - factor, 0.1f);
    std::cout << "Time speed factor: " << m_timeSpeedFactor << std::endl;
}

} // namespace rtg