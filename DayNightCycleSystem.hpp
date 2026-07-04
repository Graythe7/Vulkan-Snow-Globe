#pragma once

#include <glm/glm.hpp>
#include "VulkanDevice.hpp"
#include "FrameInfo.hpp"
#include "VulkanModel.hpp"

#include <memory>

// Forward declaration to avoid including the full header here
namespace rtg {
struct GlobalUbo;
class VulkanPipeline;
}

namespace rtg {

enum class WeatherType {
    CLEAR,
    RAIN,
    SNOW
};

class DayNightCycleSystem final{
public:
    DayNightCycleSystem(
        VulkanDevice& device,
        VkRenderPass renderPass,
        VkDescriptorSetLayout globalSetLayout,
        float globeRadius = 100.f,
        float lightDistance = 150.f);
    ~DayNightCycleSystem();

    DayNightCycleSystem(const DayNightCycleSystem&) = delete;
    DayNightCycleSystem& operator=(const DayNightCycleSystem&) = delete;

    void update(float frameTime, GlobalUbo& ubo);
    void render(FrameInfo& frameInfo, const GlobalUbo& ubo) const;

    void increaseTimeSpeed(float factor = 0.1f);
    void decreaseTimeSpeed(float factor = 0.1f);
    WeatherType getWeather() const { return m_currentWeather; }

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
    void createPipeline(VkRenderPass renderPass);

    float m_timeOfDay = 15.0f; // Start at noon (cycle duration / 4)
    float m_timeOfYear = 0.0f;
    float m_yearDuration = 240.0f; // A full year is 4 minutes
    WeatherType m_currentWeather = WeatherType::CLEAR;

    float m_timeSpeedFactor = 1.0f;
    float m_cycleDuration = 60.0f; // A full day-night cycle takes 60 seconds
    float m_globeRadius;
    float m_lightDistance;
    float m_sunScale = 20.f;
    float m_moonScale = 5.f;

    VulkanDevice& device;
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;

    std::shared_ptr<VulkanModel> sunModel;
    std::shared_ptr<VulkanModel> moonModel;
};

} // namespace rtg