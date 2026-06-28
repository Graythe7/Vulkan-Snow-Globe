#pragma once

#include "VulkanDevice.hpp"

#include <vulkan/vulkan.h>

namespace rtg {

    class Buffer final {
    public:
        Buffer(
            VulkanDevice& device,
            VkDeviceSize instanceSize,
            uint32_t instanceCount,
            VkBufferUsageFlags usageFlags,
            VkMemoryPropertyFlags memoryPropertyFlags,
            VkDeviceSize minOffsetAlignment = 1);

        ~Buffer() noexcept;

        // Disallow copy semantics
        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        VkResult map(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
        void unmap() noexcept;

        void writeToBuffer(const void* data, VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0) const;
        VkResult flush(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0) const;
        VkResult invalidate(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0) const;
        VkDescriptorBufferInfo descriptorInfo(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0) const;

        void writeToIndex(const void* data, int index) const;
        VkResult flushIndex(int index) const;
        VkDescriptorBufferInfo descriptorInfoForIndex(int index) const;
        VkResult invalidateIndex(int index) const;

        VkBuffer getBuffer() const { return m_buffer; }
        VkDeviceMemory getDeviceMemory() const { return m_memory; }
        VkDeviceSize getBufferSize() const { return m_bufferSize; }
        VkDeviceSize getInstanceSize() const { return m_instanceSize; }
        VkDeviceSize getAlignmentSize() const { return m_alignmentSize; }
        uint32_t getInstanceCount() const { return m_instanceCount; }

        static VkDeviceSize getAlignment(VkDeviceSize size, VkDeviceSize minOffsetAlignment);

    private:
        VulkanDevice& m_device;
        uint32_t m_instanceCount;   // Declared before m_instanceSize to match the initialization list
        VkDeviceSize m_instanceSize;
        VkBufferUsageFlags m_usageFlags;
        VkMemoryPropertyFlags m_memoryPropertyFlags;

        VkBuffer m_buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_memory = VK_NULL_HANDLE;
        void* m_mapped = nullptr;
        VkDeviceSize m_bufferSize = 0;
        VkDeviceSize m_alignmentSize = 0;
    };

} // namespace rtg