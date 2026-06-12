#pragma once

//***********************************
// VulkanRenderer.hpp
// A class to encapsulate Vulkan rendering setup and management
// Manages the swap chain, command buffers, and drawing functionality
//***********************************   

#include "VulkanDevice.hpp"
#include "VulkanWindow.hpp"
#include "VulkanSwapchain.hpp"

#include <vector>
#include <memory>
#include <cassert>

class VulkanRenderer {
public:
    VulkanRenderer(VulkanWindow& window, VulkanDevice& device);
    ~VulkanRenderer();

    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    VkRenderPass getSwapChainRenderPass() const { return VulkanSwapchain->getRenderPass(); }
    bool isFrameInProgress() const { return isFrameStarted; }

    VKCommandBuffer getCurrentCommandBuffer() const {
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
    std::unique_ptr<VulkanSwapchain> VulkanSwapchain;
    std::vector<VkCommandBuffer> commandBuffers;
    
    // Limits how many frames the CPU can submit before blocking
    //const int MAX_FRAMES_IN_FLIGHT = 2;
    
    uint32_t currentImageIndex = 0;
    int currentFrameIndex = 0;

    bool isFrameStarted = false;
};