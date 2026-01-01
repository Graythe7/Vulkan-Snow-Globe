#pragma once

//***********************************
// VulkanSwapchain.hpp
// A class to encapsulate Vulkan Swapchain setup and management
// Handles swapchain creation, image views, and related configurations
//***********************************

#include "VulkanDevice.hpp"
#include <vector>

struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

class VulkanSwapchain {
public:
    VulkanSwapchain(VulkanDevice& deviceRef, VkExtent2D windowExtent);
    ~VulkanSwapchain();

    // Delete copy constructors (Safety)
    VulkanSwapchain(const VulkanSwapchain&) = delete;
    VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;

    VkSwapchainKHR getSwapchain() { return swapChain; }
    VkFormat getSwapchainImageFormat() { return swapChainImageFormat; }
    VkExtent2D getSwapchainExtent() { return swapChainExtent; }
    std::vector<VkImageView> getImageViews() { return swapChainImageViews; }

private:
    VulkanDevice& device;
    VkExtent2D windowExtent;

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;
    std::vector<VkImageView> swapChainImageViews;

    void init();
    void createSwapChain();
    void createImageViews();

    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
};