#pragma once

#include "VulkanDevice.hpp"
#include "FrameInfo.hpp"
#include "VulkanPipeline.hpp"
#include "Buffer.hpp"
#include "DayNightCycleSystem.hpp" // For WeatherType

#include <vector>
#include <memory>

namespace rtg {

struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec4 color;
    float life{0.0f};

    static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
    static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
};

class ParticleSystem final{
public:
    ParticleSystem(VulkanDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
    ~ParticleSystem();

    ParticleSystem(const ParticleSystem&) = delete;
    ParticleSystem& operator=(const ParticleSystem&) = delete;

    void update(float dt, WeatherType weather, const glm::vec3& cameraPosition);
    void render(FrameInfo& frameInfo) const;
    void emitFire(const glm::vec3& position, float radius, int count);

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
    void createPipeline(VkRenderPass renderPass);
    void createVertexBuffer();

    VulkanDevice& device;
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;

    std::vector<Particle> particles;
    std::unique_ptr<Buffer> vertexBuffer;
    uint32_t activeParticles = 0;
    const uint32_t maxParticles = 10000;

    float rainEmitRate = 2000.0f; // particles per second
    float snowEmitRate = 1000.0f;
    float emitTimer = 0.0f;
    float emitAreaSize = 250.f;
};

} // namespace rtg