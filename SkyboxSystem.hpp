#pragma once

#include "VulkanDevice.hpp"
#include "FrameInfo.hpp"
#include "GameObject.hpp"

#include <memory>

namespace rtg {
class VulkanPipeline; // Forward declaration

class SkyboxSystem final {
public:
    SkyboxSystem(
        VulkanDevice &device, 
        VkRenderPass renderPass, 
        VkDescriptorSetLayout globalSetLayout,
        VkDescriptorSetLayout textureSetLayout);
    ~SkyboxSystem();

    SkyboxSystem(const SkyboxSystem &) = delete;
    SkyboxSystem &operator=(const SkyboxSystem &) = delete;

    void render(FrameInfo& frameInfo, GameObject& globe) const;

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout);
    void createPipeline(VkRenderPass renderPass);

    VulkanDevice &device;
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
};
} // namespace rtg
