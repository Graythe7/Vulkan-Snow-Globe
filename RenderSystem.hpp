#pragma once 

#include "Camera.hpp"
#include "VulkanDevice.hpp"
#include "GameObject.hpp"
#include "VulkanPipeline.hpp"

#include <memory>
#include <vector>

namespace rtg {
class RenderSystem{
public:
    RenderSystem(VulkanDevice &device, VkRenderPass renderPass);
    ~RenderSystem();

    RenderSystem(const RenderSystem &) = delete;
    RenderSystem &operator=(const RenderSystem &) = delete;

    void renderGameObjects(
        VkCommandBuffer commandBuffer, 
        std::vector<GameObject> &gameObjects,
        const Camera &camera
    );

private:
    void createPipelineLayout();
    void createPipeline(VkRenderPass renderPass);

    VulkanDevice &device;

    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
};
} // namespace rtg