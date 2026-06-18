#pragma once

//***********************************
// VulkanRenderer.hpp

//***********************************   

#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanWindow.hpp"

#include <cassert>
#include <vector>
#include <memory>

namespace rtg{
class VulkanRenderer {
public:
    VulkanRenderer(VulkanWindow& window, VulkanDevice& device);
    ~VulkanRenderer();

    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    VkRenderPass getSwapChainRenderPass() const { return swapchain->getRenderPass(); }
    bool isFrameInProgress() const { return isFrameStarted; }

    VkCommandBuffer getCurrentCommandBuffer() const {
        assert(isFrameStarted && "Cannot get command buffer when frame not in progress");
        return commandBuffers[currentFrameIndex];
    }

    int getFrameIndex() const {
        assert(isFrameStarted && "Cannot get frame index when frame not in progress");
        return currentFrameIndex;
    }

    // draws the frame 
    VkCommandBuffer beginFrame();
    void endFrame();
    void beginSwapChainRenderPass(VkCommandBuffer commandBuffer);
    void endSwapChainRenderPass(VkCommandBuffer commandBuffer);

private:
    void createCommandBuffers();  
    void freeCommandBuffers(); 
    void recreateSwapchain(); 

    VulkanWindow& window;
    VulkanDevice& device;
    std::unique_ptr<VulkanSwapchain> swapchain;
    std::vector<VkCommandBuffer> commandBuffers;
    
    uint32_t currentImageIndex = 0;
    int currentFrameIndex = 0;

    bool isFrameStarted = false;
};
}   // namespace rtg