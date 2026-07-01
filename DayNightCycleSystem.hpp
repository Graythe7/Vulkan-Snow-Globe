#pragma once

#include <glm/glm.hpp>

// Forward declaration to avoid including the full header here
namespace rtg {
struct GlobalUbo;
}

namespace rtg {

class DayNightCycleSystem {
public:
    DayNightCycleSystem();

    void update(float frameTime, GlobalUbo& ubo);

    void increaseTimeSpeed(float factor = 0.1f);
    void decreaseTimeSpeed(float factor = 0.1f);

private:
    float m_timeOfDay = 15.0f; // Start at noon (cycle duration / 4)
    float m_timeSpeedFactor = 1.0f;
    float m_cycleDuration = 60.0f; // A full day-night cycle takes 60 seconds
};

} // namespace rtg