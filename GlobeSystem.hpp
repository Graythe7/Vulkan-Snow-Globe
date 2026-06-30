#pragma once

#include "VulkanDevice.hpp"
#include "VulkanModel.hpp"
#include "FrameInfo.hpp"
#include "VulkanTexture.hpp"

#include <memory>

namespace rtg {
class VulkanPipeline; // Forward declaration

class GlobeSystem final {
public:
    GlobeSystem(
        VulkanDevice &device, 
        VkRenderPass renderPass, 
        VkDescriptorSetLayout globalSetLayout,
        VkDescriptorSetLayout textureSetLayout);
    ~GlobeSystem();

    GlobeSystem(const GlobeSystem &) = delete;
    GlobeSystem &operator=(const GlobeSystem &) = delete;

    void loadGlobe(const std::string& modelPath, const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool);
    void render(FrameInfo& frameInfo, const glm::vec3& cameraPosition) const;

    void setScale(float scale);
    void setPosition(const glm::vec3& position);
    float getScale() const { return m_scale; }

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout);
    void createPipeline(VkRenderPass renderPass);

    VulkanDevice &device;
    std::unique_ptr<VulkanPipeline> insidePipeline;
    std::unique_ptr<VulkanPipeline> outsidePipeline;
    VkPipelineLayout pipelineLayout;

    std::shared_ptr<VulkanModel> globeModel;
    std::unique_ptr<VulkanTexture> globeTexture;

    float m_scale{4.f};
    glm::vec3 m_position{0.f, 0.f, 0.f};
};
} // namespace rtg
