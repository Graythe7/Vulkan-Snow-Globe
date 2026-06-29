#pragma once

#include "VulkanDevice.hpp"
#include "VulkanModel.hpp"
#include "FrameInfo.hpp"
#include "GameObject.hpp"
#include "VulkanTexture.hpp"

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

    void loadSkybox(const std::string& modelPath, const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool);
    void render(FrameInfo& frameInfo, const glm::vec3& cameraPosition) const;
    float getGlobeRadius() const { return 10.f; }

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout);
    void createPipeline(VkRenderPass renderPass);

    VulkanDevice &device;
    std::unique_ptr<VulkanPipeline> insidePipeline;
    std::unique_ptr<VulkanPipeline> outsidePipeline;
    VkPipelineLayout pipelineLayout;

    std::shared_ptr<VulkanModel> skyboxModel;
    std::unique_ptr<VulkanTexture> skyboxTexture;
};
} // namespace rtg
