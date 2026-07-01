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
    const float sunAngle = (timeInCycle / m_cycleDuration) * glm::two_pi<float>();
    const float moonAngle = sunAngle + glm::pi<float>();

    // --- Sun ---
    // The sun's direction rotates around the world's Z-axis.
    ubo.sunDirection = glm::normalize(glm::vec3(sin(sunAngle), -cos(sunAngle), -0.2f));

    // Sun intensity is 1.0 at noon (angle=0) and 0.0 at midnight (angle=PI).
    const float sunIntensity = glm::clamp(cos(sunAngle), 0.0f, 1.0f);
    const glm::vec4 sunBaseColor{1.0f, 0.95f, 0.8f, 1.0f};  // Bright, warm sun
    ubo.sunColor = sunBaseColor * sunIntensity;

    // --- Moon ---
    // The moon is on the opposite side of the world.
    ubo.moonDirection = glm::normalize(glm::vec3(sin(moonAngle), -cos(moonAngle), -0.15f));

    // Moon intensity is 1.0 at midnight (angle=PI) and 0.0 at noon (angle=0).
    const float moonIntensity = glm::clamp(cos(moonAngle), 0.0f, 1.0f);
    const glm::vec4 moonBaseColor{0.6f, 0.8f, 1.0f, 0.1f}; // Dim, cool moon (increased intensity slightly)
    ubo.moonColor = moonBaseColor * moonIntensity;

    // --- Ambient Light ---
    // Ambient light is stronger during the day.
    const float dayAmbient = 0.03f;
    const float nightAmbient = 0.01f;
    ubo.ambientLightColor = {1.f, 1.f, 1.f, glm::mix(nightAmbient, dayAmbient, sunIntensity)};

    // --- Visualization Positions ---
    // Position the light source objects (sun/moon visualization) far outside the globe.
    const float globeRadius = 100.f;
    const float lightDistance = globeRadius + 300.f; // Place them far away
    ubo.sunPosition = ubo.sunDirection * -lightDistance;
    ubo.moonPosition = ubo.moonDirection * -lightDistance;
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