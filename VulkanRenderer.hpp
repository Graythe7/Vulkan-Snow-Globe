#pragma once

//***********************************
// VulkanRenderer.hpp
// A class to encapsulate Vulkan rendering setup and management
// Handles render pass, framebuffers, command buffers, and render loop sync
//***********************************   

#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"

#include <vector>
#include <memory>
#include <cassert>

class VulkanRenderer {
public:
    VulkanRenderer(VulkanDevice& device, VulkanSwapchain& swapchain);
    ~VulkanRenderer();

    // Prevent copying
    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    VkRenderPass getRenderPass() const { return renderPass; }
    
    // Abstracted frame control methods for the main loop
    VkCommandBuffer beginFrame();
    void endFrame();
    void beginSwapChainRenderPass(VkCommandBuffer commandBuffer);
    void endSwapChainRenderPass(VkCommandBuffer commandBuffer);

    int getFrameIndex() const {
        assert(isFrameStarted && "Cannot get frame index when frame not in progress");
        return currentFrameIndex;
    }

private:
    VulkanDevice& device;
    VulkanSwapchain& swapchain;

    VkRenderPass renderPass;
    std::vector<VkFramebuffer> swapChainFramebuffers;
    VkCommandPool commandPool;
    std::vector<VkCommandBuffer> commandBuffers;
    
    // Limits how many frames the CPU can submit before blocking
    const int MAX_FRAMES_IN_FLIGHT = 2;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;
    
    uint32_t currentImageIndex = 0;
    int currentFrameIndex = 0;
    bool isFrameStarted = false;

    void createRenderPass();
    void createFramebuffers();
    void createCommandPool();
    void createCommandBuffers();
    void createSyncObjects();
    void recreateSwapchain();
    void freeCommandBuffers();
};