#pragma once

#include "Descriptors.hpp"
#include "VulkanDevice.hpp"
#include <string>

namespace rtg {
class VulkanTexture final {
public:
    VulkanTexture(VulkanDevice& device, const std::string& filePath);
    ~VulkanTexture();

    // Delete copy constructors to prevent dangling hardware pointer aliases
    VulkanTexture(const VulkanTexture&) = delete;
    VulkanTexture& operator=(const VulkanTexture&) = delete;

    VkImageView getImageView() const { return textureImageView; }
    VkSampler getSampler() const { return textureSampler; }
    VkDescriptorSet getDescriptorSet() const { return descriptorSet; }

    VkDescriptorImageInfo descriptorInfo() const;

    void buildDescriptorSet(DescriptorSetLayout& layout, DescriptorPool& pool) const;

private:
    VulkanDevice& vulkanDevice;

    VkImage textureImage = VK_NULL_HANDLE;
    VkDeviceMemory textureImageMemory = VK_NULL_HANDLE;
    VkImageView textureImageView = VK_NULL_HANDLE;
    VkSampler textureSampler = VK_NULL_HANDLE;
    VkDescriptorSet descriptorSet = VK_NULL_HANDLE;

    // Helper utilities to isolate complex raw Vulkan image layouts
    void createImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling,
        VkImageUsageFlags usage, VkMemoryPropertyFlags properties);
    void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout) const;
    void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height) const;
    void createImageView(VkFormat format);
    void createTextureSampler();
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) const;
};
} // namespace rtg