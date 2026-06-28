#pragma once

//***********************************
// VulkanSwapchain.hpp
// A class to encapsulate Vulkan Swapchain setup and management
//***********************************

#include "VulkanDevice.hpp"

#include <memory>
#include <string>
#include <vector>

namespace rtg {

class VulkanSwapchain final {
public:
    static constexpr int MAX_FRAMES_IN_FLIGHT = 2;

    VulkanSwapchain(VulkanDevice& deviceRef, const VkExtent2D& windowExtent);
    VulkanSwapchain(
        VulkanDevice& deviceRef, const VkExtent2D& windowExtent, std::shared_ptr<VulkanSwapchain> previous);
    ~VulkanSwapchain();

    // Delete copy constructors (Safety)
    VulkanSwapchain(const VulkanSwapchain&) = delete;
    VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;

    VkFramebuffer getFrameBuffer(int index) const { return swapChainFramebuffers[index]; }
    VkRenderPass getRenderPass() const { return renderPass; }
    VkImageView getImageView(int index) const { return swapChainImageViews[index]; }
    size_t imageCount() const { return swapChainImages.size(); }
    VkFormat getSwapChainImageFormat() const { return swapChainImageFormat; }
    const VkExtent2D& getSwapChainExtent() const { return swapChainExtent; }
    uint32_t width() const { return swapChainExtent.width; }
    uint32_t height() const { return swapChainExtent.height; }

    float extentAspectRatio() const {
    return static_cast<float>(swapChainExtent.width) / static_cast<float>(swapChainExtent.height);
    }

    VkFormat findDepthFormat() const;

    VkResult acquireNextImage(uint32_t *imageIndex);
    VkResult submitCommandBuffers(const VkCommandBuffer* buffers, const uint32_t* imageIndex);

    bool compareSwapFormats(const VulkanSwapchain &_swapChain) const {
    return _swapChain.swapChainDepthFormat == swapChainDepthFormat &&
           _swapChain.swapChainImageFormat == swapChainImageFormat;
    } 

private:
    void init();
    void createSwapChain();
    void createImageViews();
    void createDepthResources();
    void createRenderPass();
    void createFramebuffers();
    void createSyncObjects();

    // Helper functions
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(
        const std::vector<VkSurfaceFormatKHR>& availableFormats) const; 
    VkPresentModeKHR chooseSwapPresentMode(
        const std::vector<VkPresentModeKHR>& availablePresentModes) const; 
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities) const;

    VkFormat swapChainImageFormat;
    VkFormat swapChainDepthFormat;
    VkExtent2D swapChainExtent;

    std::vector<VkFramebuffer> swapChainFramebuffers;
    VkRenderPass renderPass = VK_NULL_HANDLE;

    std::vector<VkImage> depthImages;
    std::vector<VkDeviceMemory> depthImageMemorys;
    std::vector<VkImageView> depthImageViews;
    std::vector<VkImage> swapChainImages;
    std::vector<VkImageView> swapChainImageViews;

    VulkanDevice& device;
    VkExtent2D windowExtent;

    VkSwapchainKHR swapChain = VK_NULL_HANDLE;
    std::shared_ptr<VulkanSwapchain> oldSwapChain = nullptr;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;
    std::vector<VkFence> imagesInFlight;
    size_t currentFrame = 0;
};
} // namespace rtg