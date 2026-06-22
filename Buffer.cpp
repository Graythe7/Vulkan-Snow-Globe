//-----------------------------------------------------------------------------
//Encapulating a Vulkan buffer and its memory. 
//-----------------------------------------------------------------------------

#include "Buffer.hpp"

#include <cassert>
#include <cstring>

namespace rtg {

//Returns the minimum instance size required to be compatible with devices minOffsetAlignment
VkDeviceSize Buffer::getAlignment(VkDeviceSize instanceSize, VkDeviceSize minOffsetAlignment) {
  if (minOffsetAlignment > 0) {
    return (instanceSize + minOffsetAlignment - 1) & ~(minOffsetAlignment - 1);
  }
  return instanceSize;
}

Buffer::Buffer(
    VulkanDevice &device,
    VkDeviceSize instanceSize,
    uint32_t instanceCount,
    VkBufferUsageFlags usageFlags,
    VkMemoryPropertyFlags memoryPropertyFlags,
    VkDeviceSize minOffsetAlignment)
    : device{device},
      instanceSize{instanceSize},
      instanceCount{instanceCount},
      usageFlags{usageFlags},
      memoryPropertyFlags{memoryPropertyFlags} {
  alignmentSize = getAlignment(instanceSize, minOffsetAlignment);
  bufferSize = alignmentSize * instanceCount;
  device.createBuffer(bufferSize, usageFlags, memoryPropertyFlags, buffer, memory);
}

Buffer::~Buffer() {
  unmap();
  vkDestroyBuffer(device.getDevice(), buffer, nullptr);
  vkFreeMemory(device.getDevice(), memory, nullptr);
}

//Map a memory range of this buffer. If successful, mapped points to the specified buffer range.
VkResult Buffer::map(VkDeviceSize size, VkDeviceSize offset) {
  assert(buffer && memory && "Called map on buffer before create");
//   if (size == VK_WHOLE_SIZE) {
//     return vkMapMemory(device.getDevice(), memory, 0, bufferSize, 0, &mapped);
//   }
  return vkMapMemory(device.getDevice(), memory, offset, size, 0, &mapped);
}

//Unmap a mapped memory range
void Buffer::unmap() {
  if (mapped) {
    vkUnmapMemory(device.getDevice(), memory);
    mapped = nullptr;
  }
}

//Copies the specified data to the mapped buffer. Default value writes whole buffer range
void Buffer::writeToBuffer(void *data, VkDeviceSize size, VkDeviceSize offset) {
  assert(mapped && "Cannot copy to unmapped buffer");

  if (size == VK_WHOLE_SIZE) {
    memcpy(mapped, data, bufferSize);
  } else {
    char *memOffset = (char *)mapped;
    memOffset += offset;
    memcpy(memOffset, data, size);
  }
}

//Flush a memory range of the buffer to make it visible to the device
VkResult Buffer::flush(VkDeviceSize size, VkDeviceSize offset) {
  VkMappedMemoryRange mappedRange = {};
  mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
  mappedRange.memory = memory;
  mappedRange.offset = offset;
  mappedRange.size = size;
  return vkFlushMappedMemoryRanges(device.getDevice(), 1, &mappedRange);
}

//Invalidate a memory range of the buffer to make it visible to the host
VkResult Buffer::invalidate(VkDeviceSize size, VkDeviceSize offset) {
  VkMappedMemoryRange mappedRange = {};
  mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
  mappedRange.memory = memory;
  mappedRange.offset = offset;
  mappedRange.size = size;
  return vkInvalidateMappedMemoryRanges(device.getDevice(), 1, &mappedRange);
}

//Create a buffer info descriptor
VkDescriptorBufferInfo Buffer::descriptorInfo(VkDeviceSize size, VkDeviceSize offset) {
  return VkDescriptorBufferInfo{
      buffer,
      offset,
      size,
  };
}

//Copies "instanceSize" bytes of data to the mapped buffer at an offset of index * alignmentSize
void Buffer::writeToIndex(void *data, int index) {
  writeToBuffer(data, instanceSize, index * alignmentSize);
}

//Flush the memory range at index * alignmentSize of the buffer to make it visible to the device
VkResult Buffer::flushIndex(int index) { return flush(alignmentSize, index * alignmentSize); }

//Create a buffer info descriptor
VkDescriptorBufferInfo Buffer::descriptorInfoForIndex(int index) {
  return descriptorInfo(alignmentSize, index * alignmentSize);
}

//Invalidate a memory range of the buffer to make it visible to the host
VkResult Buffer::invalidateIndex(int index) {
  return invalidate(alignmentSize, index * alignmentSize);
}
}   // namespace rtg