#pragma once

//***********************************
// VulkanRenderer.hpp
// A class to encapsulate Vulkan rendering setup and management
// Handles render pass, framebuffers, and command buffers
//***********************************   

#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"

#include <vector>

class VulkanRenderer {
public:
    VulkanRenderer(VulkanDevice& device, VulkanSwapchain& swapchain);
    ~VulkanRenderer();

    // Prevent copying
    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    VkRenderPass getRenderPass() { return renderPass; }

private:
    VulkanDevice& device;
    VulkanSwapchain& swapchain;

    VkRenderPass renderPass;
    std::vector<VkFramebuffer> swapChainFramebuffers;
    VkCommandPool commandPool;
    std::vector<VkCommandBuffer> commandBuffers;

    void createRenderPass();
    void createFramebuffers();
    void createCommandPool();
    void createCommandBuffers();
};