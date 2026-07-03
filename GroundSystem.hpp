#pragma once

#include "VulkanDevice.hpp"
#include "VulkanModel.hpp"
#include "FrameInfo.hpp"
#include "VulkanTexture.hpp"

#include <memory>

namespace rtg {
class VulkanPipeline; // Forward declaration
class DescriptorSetLayout;
class DescriptorPool;

class GroundSystem final {
public:
    GroundSystem(
        VulkanDevice &device, 
        VkRenderPass renderPass, 
        VkDescriptorSetLayout globalSetLayout,
        VkDescriptorSetLayout textureSetLayout);
    ~GroundSystem();

    GroundSystem(const GroundSystem &) = delete;
    GroundSystem &operator=(const GroundSystem &) = delete;

    void loadGround(const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool);
    void render(FrameInfo& frameInfo) const;

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout);
    void createPipeline(VkRenderPass renderPass);
    void createGroundModel();

    VulkanDevice &device;
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;

    std::shared_ptr<VulkanModel> groundModel;
    std::unique_ptr<VulkanTexture> groundTexture;
};
} // namespace rtg