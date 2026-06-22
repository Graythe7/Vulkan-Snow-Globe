#pragma once 

#include "Camera.hpp"
#include "VulkanDevice.hpp"
#include "FrameInfo.hpp"
#include "GameObject.hpp"
#include "VulkanPipeline.hpp"

#include <memory>
#include <vector>

namespace rtg {
class RenderSystem{
public:
    RenderSystem(VulkanDevice &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
    ~RenderSystem();

    RenderSystem(const RenderSystem &) = delete;
    RenderSystem &operator=(const RenderSystem &) = delete;

    void renderGameObjects(FrameInfo &frameInfo, std::vector<GameObject> &gameObjects);

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
    void createPipeline(VkRenderPass renderPass);

    VulkanDevice &device;
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
};
} // namespace rtg