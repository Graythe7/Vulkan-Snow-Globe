#include "DayNightCycleSystem.hpp"
#include "GlobalUbo.hpp"
#include "VulkanPipeline.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm> 
#include <iostream>
#include <stdexcept>
#include <cassert>

namespace rtg {

struct PointLightPushConstants {
    glm::mat4 modelMatrix{1.f};
    glm::vec4 color;
};

DayNightCycleSystem::DayNightCycleSystem(
    VulkanDevice& vulkanDevice,
    VkRenderPass renderPass,
    VkDescriptorSetLayout globalSetLayout,
    float globeRadius,
    float lightDistance)
    : m_globeRadius(globeRadius), m_lightDistance(lightDistance), device{ vulkanDevice } {
    createPipelineLayout(globalSetLayout);
    createPipeline(renderPass);
    sunModel = VulkanModel::createModelFromFile(this->device, "models/sphere.obj");
    moonModel = VulkanModel::createModelFromFile(this->device, "models/sphere.obj");
}

DayNightCycleSystem::~DayNightCycleSystem() {
    try {
        if (pipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Exception caught in ~DayNightCycleSystem: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown exception caught in ~DayNightCycleSystem." << std::endl;
    }
}

void DayNightCycleSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout) {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(PointLightPushConstants);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) !=
        VK_SUCCESS) {
        throw std::runtime_error("failed to create pipeline layout!");
    }
}

void DayNightCycleSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

    PipelineConfigInfo pipelineConfig{};
    VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipelineConfig.depthStencilInfo.depthWriteEnable = VK_FALSE;
    pipelineConfig.colorBlendAttachment.blendEnable = VK_FALSE;

    pipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/point_light.vert.spv",
        "shaders/point_light.frag.spv",
        pipelineConfig);
}

void DayNightCycleSystem::update(float frameTime, GlobalUbo& ubo) {
    m_timeOfDay += frameTime * m_timeSpeedFactor;
    m_timeOfYear += frameTime * m_timeSpeedFactor;
    m_timeOfYear = fmod(m_timeOfYear, m_yearDuration);

    // Simple seasonal logic: 0-0.25 spring, 0.25-0.5 summer, 0.5-0.75 autumn, 0.75-1.0 winter
    const float season = m_timeOfYear / m_yearDuration;
    if (season > 0.25f && season < 0.5f) { // "Summer"
        // 50% chance of rain in summer
        m_currentWeather = (fmod(m_timeOfYear, 20.f) > 10.f) ? WeatherType::RAIN : WeatherType::CLEAR;
    } else if (season > 0.75f) { // "Winter"
        // 50% chance of snow in winter
        m_currentWeather = (fmod(m_timeOfYear, 30.f) > 15.f) ? WeatherType::SNOW : WeatherType::CLEAR;
    } else {
        m_currentWeather = WeatherType::CLEAR;
    }

    const float timeInCycle = fmod(m_timeOfDay, m_cycleDuration); 
    const float sunAngle = (timeInCycle / m_cycleDuration) * glm::two_pi<float>();
    const float moonAngle = sunAngle + glm::pi<float>();
    
    // --- Sun --- // The sun's direction rotates around the world's Z-axis.
    ubo.sunDirection = glm::normalize(glm::vec3(sin(sunAngle), -cos(sunAngle), -0.2f));

    // Sun intensity is 1.0 at noon (angle=0) and 0.0 at midnight (angle=PI).
    const float sunIntensity = glm::clamp(cos(sunAngle), 0.0f, 1.0f);
    const glm::vec4 sunBaseColor{1.0f, 0.95f, 0.8f, 1.0f};  // Bright, warm sun
    ubo.sunColor = sunBaseColor * sunIntensity;

    // --- Moon --- // The moon is on the opposite side of the world.
    ubo.moonDirection = glm::normalize(glm::vec3(sin(moonAngle), -cos(moonAngle), -0.15f));

    // Moon intensity is 1.0 at midnight (angle=PI) and 0.0 at noon (angle=0).
    const float moonIntensity = glm::clamp(cos(moonAngle), 0.0f, 1.0f);
    const glm::vec4 moonBaseColor{0.6f, 0.8f, 1.0f, 0.1f}; // Dim, cool moon (increased intensity slightly)
    ubo.moonColor = moonBaseColor * moonIntensity;

    // --- Ambient Light --- // Ambient light is stronger during the day.
    const float dayAmbient = 0.03f;
    const float nightAmbient = 0.01f;
    ubo.ambientLightColor = {1.f, 1.f, 1.f, glm::mix(nightAmbient, dayAmbient, sunIntensity)};

    // --- Visualization Positions --- // Position the light source objects (sun/moon visualization) far outside the globe.
    const float lightVisibleDistance = m_globeRadius + m_lightDistance; // Place them far away
    ubo.sunPosition = ubo.sunDirection * -lightVisibleDistance;
    ubo.moonPosition = ubo.moonDirection * -lightVisibleDistance;

    ubo.sunScale = m_sunScale;
    ubo.moonScale = m_moonScale;
}

void DayNightCycleSystem::render(FrameInfo& frameInfo, const GlobalUbo& ubo) const {
    pipeline->bind(frameInfo.commandBuffer);

    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0,
        1,
        &frameInfo.globalDescriptorSet,
        0,
        nullptr);

    // Render Sun
    if (ubo.sunColor.a > 0.01f) { // Only render if visible
        PointLightPushConstants push{};
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.f), ubo.sunPosition);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(ubo.sunScale));
        push.modelMatrix = modelMatrix;
        push.color = ubo.sunColor;

        vkCmdPushConstants(
            frameInfo.commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(PointLightPushConstants),
            &push);
        sunModel->bind(frameInfo.commandBuffer);
        sunModel->draw(frameInfo.commandBuffer);
    }

    // Render Moon
    if (ubo.moonColor.a > 0.01f) { // Only render if visible
        PointLightPushConstants push{};
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.f), ubo.moonPosition);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(ubo.moonScale));
        push.modelMatrix = modelMatrix;
        push.color = ubo.moonColor;

        vkCmdPushConstants(
            frameInfo.commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(PointLightPushConstants),
            &push);
        moonModel->bind(frameInfo.commandBuffer);
        moonModel->draw(frameInfo.commandBuffer);
    }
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