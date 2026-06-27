//-----------------------------------------------------------------------------
//Encapulating a Vulkan buffer and its memory. 
//-----------------------------------------------------------------------------

#include "Buffer.hpp"

#include <cassert>
#include <cstring>

namespace rtg {

//Returns the minimum instance size required to be compatible with devices minOffsetAlignment
VkDeviceSize Buffer::getAlignment(VkDeviceSize size, VkDeviceSize minOffsetAlignment) {
    if (minOffsetAlignment > 0) {
        return (size + minOffsetAlignment - 1) & ~(minOffsetAlignment - 1);
    }
    return size;
}

Buffer::Buffer(
    VulkanDevice& device,
    VkDeviceSize instanceSize,
    uint32_t instanceCount,
    VkBufferUsageFlags usageFlags,
    VkMemoryPropertyFlags memoryPropertyFlags,
    VkDeviceSize minOffsetAlignment)
    : m_device{ device },
    m_instanceCount{ instanceCount },
    m_instanceSize{ instanceSize },
    m_usageFlags{ usageFlags },
    m_memoryPropertyFlags{ memoryPropertyFlags } {
    m_alignmentSize = getAlignment(m_instanceSize, minOffsetAlignment);
    m_bufferSize = m_alignmentSize * m_instanceCount;
    m_device.createBuffer(m_bufferSize, m_usageFlags, m_memoryPropertyFlags, m_buffer, m_memory);
}

Buffer::~Buffer() noexcept {
    try {
        unmap();
        if (m_buffer != VK_NULL_HANDLE) {
            vkDestroyBuffer(m_device.getDevice(), m_buffer, nullptr);
        }
        if (m_memory != VK_NULL_HANDLE) {
            vkFreeMemory(m_device.getDevice(), m_memory, nullptr);
        }
    }
    catch (...) {
        // Destructors should never throw. Catching all avoids termination.
    }
}

//Map a memory range of this buffer. If successful, mapped points to the specified buffer range.
VkResult Buffer::map(VkDeviceSize size, VkDeviceSize offset) {
    if (!(m_buffer && m_memory)) {
    #ifndef NDEBUG
            std::abort(); // Replaced assert macro to eliminate toolchain C-style cast warnings
    #endif
    }
    
    return vkMapMemory(m_device.getDevice(), m_memory, offset, size, 0, &m_mapped);
}

//Unmap a mapped memory range
void Buffer::unmap() noexcept {
  if (m_mapped) {
    vkUnmapMemory(m_device.getDevice(), m_memory);
    m_mapped = nullptr;
  }
}

//Copies the specified data to the mapped buffer. Default value writes whole buffer range
void Buffer::writeToBuffer(const void* data, VkDeviceSize size, VkDeviceSize offset) const {
    if (!m_mapped) {
    #ifndef NDEBUG
            std::abort(); // Replaced assert macro to eliminate toolchain C-style cast warnings
    #endif
    }

    if (size == VK_WHOLE_SIZE) {
        std::memcpy(m_mapped, data, m_bufferSize);
    }
    else {
        char* memOffset = reinterpret_cast<char*>(m_mapped);
        memOffset += offset;
        std::memcpy(memOffset, data, size);
    }
}

//Flush a memory range of the buffer to make it visible to the device
VkResult Buffer::flush(VkDeviceSize size, VkDeviceSize offset) const {
    VkMappedMemoryRange mappedRange = {};
    mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
    mappedRange.memory = m_memory;
    mappedRange.offset = offset;
    mappedRange.size = size;
    return vkFlushMappedMemoryRanges(m_device.getDevice(), 1, &mappedRange);
}

//Invalidate a memory range of the buffer to make it visible to the host
VkResult Buffer::invalidate(VkDeviceSize size, VkDeviceSize offset) const {
    VkMappedMemoryRange mappedRange = {};
    mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
    mappedRange.memory = m_memory;
    mappedRange.offset = offset;
    mappedRange.size = size;
    return vkInvalidateMappedMemoryRanges(m_device.getDevice(), 1, &mappedRange);
}

//Create a buffer info descriptor
VkDescriptorBufferInfo Buffer::descriptorInfo(VkDeviceSize size, VkDeviceSize offset) const {
  return VkDescriptorBufferInfo{
      m_buffer,
      offset,
      size,
  };
}

//Copies "instanceSize" bytes of data to the mapped buffer at an offset of index * alignmentSize
void Buffer::writeToIndex(const void* data, int index) const {
    writeToBuffer(data, m_instanceSize, static_cast<VkDeviceSize>(index) * m_alignmentSize);
}

//Flush the memory range at index * alignmentSize of the buffer to make it visible to the device
VkResult Buffer::flushIndex(int index) const { return flush(m_alignmentSize, static_cast<VkDeviceSize>(index) * m_alignmentSize); }

//Create a buffer info descriptor
VkDescriptorBufferInfo Buffer::descriptorInfoForIndex(int index) const {
    return descriptorInfo(m_alignmentSize, static_cast<VkDeviceSize>(index) * m_alignmentSize);
}

//Invalidate a memory range of the buffer to make it visible to the host
VkResult Buffer::invalidateIndex(int index) const {
    return invalidate(m_alignmentSize, static_cast<VkDeviceSize>(index) * m_alignmentSize);
}
}   // namespace rtg