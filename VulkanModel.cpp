#include "VulkanModel.hpp"

#include <cstring>
#include <stdexcept>
#include <cassert>

namespace rtg {
VulkanModel::VulkanModel(VulkanDevice& device, const std::vector<Vertex>& vertices)
    : device(device) {
    createVertexBuffers(vertices);
    //createIndexBuffers(indices); // Allocate the secondary layout map
}

VulkanModel::~VulkanModel() {
    vkDestroyBuffer(device.getDevice(), vertexBuffer, nullptr);
    vkFreeMemory(device.getDevice(), vertexBufferMemory, nullptr);

    // if (hasIndexBuffer) {
    //     vkDestroyBuffer(device.getDevice(), indexBuffer, nullptr);
    //     vkFreeMemory(device.getDevice(), indexBufferMemory, nullptr);
    // }
}

// Helper utility to handle hardware buffer generation properties on the device context
// (Injected locally to maintain high internal class cohesion and remove duplicate code blocks)
// static void createHardwareBuffer(
//     VkDevice logicalDevice,
//     VkPhysicalDevice physicalDevice,
//     VkDeviceSize size,
//     VkBufferUsageFlags usage,
//     VkMemoryPropertyFlags properties,
//     VkBuffer& buffer,
//     VkDeviceMemory& bufferMemory
// ) {
//     VkBufferCreateInfo bufferInfo{};
//     bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
//     bufferInfo.size = size;
//     bufferInfo.usage = usage;
//     bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

//     if (vkCreateBuffer(logicalDevice, &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
//         throw std::runtime_error("failed to create graphics hardware buffer!");
//     }

//     VkMemoryRequirements memRequirements;
//     vkGetBufferMemoryRequirements(logicalDevice, buffer, &memRequirements);

//     VkPhysicalDeviceMemoryProperties memProperties;
//     vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

//     uint32_t memoryTypeIndex = 0;
//     bool found = false;
//     for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
//         if ((memRequirements.memoryTypeBits & (1 << i)) &&
//             (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
//             memoryTypeIndex = i;
//             found = true;
//             break;
//         }
//     }

//     if (!found) {
//         throw std::runtime_error("failed to find suitable graphics card memory type page!");
//     }

//     VkMemoryAllocateInfo allocInfo{};
//     allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
//     allocInfo.allocationSize = memRequirements.size;
//     allocInfo.memoryTypeIndex = memoryTypeIndex;

//     if (vkAllocateMemory(logicalDevice, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
//         throw std::runtime_error("failed to allocate graphics memory segment!");
//     }

//     vkBindBufferMemory(logicalDevice, buffer, bufferMemory, 0);
// }

void VulkanModel::createVertexBuffers(const std::vector<Vertex>& vertices) {
    vertexCount = static_cast<uint32_t>(vertices.size());
    assert(vertexCount >= 3 && "Vertex count must be at least 3");
    VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;

    // Allocate host-visible staging memory block via your upgraded device interface
    //VkBuffer stagingBuffer;
    //VkDeviceMemory stagingBufferMemory;
    device.createBuffer(
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        vertexBuffer,
        vertexBufferMemory
        //stagingBuffer,
        //stagingBufferMemory
    );

    // Map CPU pointer and copy vertex parameters up into the staging layer
    void* data;
    vkMapMemory(device.getDevice(), vertexBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, vertices.data(), (size_t)bufferSize);
    vkUnmapMemory(device.getDevice(), vertexBufferMemory);

    // Allocate high-performance, GPU-private target space
    // device.createBuffer(
    //     bufferSize,
    //     VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
    //     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
    //     vertexBuffer,
    //     vertexBufferMemory
    // );

    // // Flash data content across hardware channels into Private VRAM
    // device.copyBuffer(stagingBuffer, vertexBuffer, bufferSize);

    // // Immediate cleanup of temporary host variables
    // vkDestroyBuffer(device.getDevice(), stagingBuffer, nullptr);
    // vkFreeMemory(device.getDevice(), stagingBufferMemory, nullptr);
}


// void VulkanModel::createIndexBuffers(const std::vector<uint32_t>& indices) {
//     indexCount = static_cast<uint32_t>(indices.size());
//     hasIndexBuffer = indexCount > 0;

//     if (!hasIndexBuffer) return;

//     VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;

//     // Allocate host-visible space for staging index attributes
//     VkBuffer stagingBuffer;
//     VkDeviceMemory stagingBufferMemory;
//     device.createBuffer(
//         bufferSize,
//         VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
//         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
//         stagingBuffer,
//         stagingBufferMemory
//     );

//     // Stream elements out into mapped visibility pages
//     void* data;
//     vkMapMemory(device.getDevice(), stagingBufferMemory, 0, bufferSize, 0, &data);
//     memcpy(data, indices.data(), (size_t)bufferSize);
//     vkUnmapMemory(device.getDevice(), stagingBufferMemory);

//     // Allocate device-local index VRAM storage space
//     device.createBuffer(
//         bufferSize,
//         VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
//         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
//         indexBuffer,
//         indexBufferMemory
//     );

//     // Transfer index buffers into private graphics VRAM channels
//     device.copyBuffer(stagingBuffer, indexBuffer, bufferSize);

//     // Free local staging allocations completely
//     vkDestroyBuffer(device.getDevice(), stagingBuffer, nullptr);
//     vkFreeMemory(device.getDevice(), stagingBufferMemory, nullptr);
// }


void VulkanModel::draw(VkCommandBuffer commandBuffer) {
    vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);

    // if (hasIndexBuffer) {
    //     vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0, 0, 0);
    // }
    // else {
    //     vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
    // }
}

void VulkanModel::bind(VkCommandBuffer commandBuffer) {
    VkBuffer buffers[] = { vertexBuffer };
    VkDeviceSize offsets[] = { 0 };
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);

    // if (hasIndexBuffer) {
    //     vkCmdBindIndexBuffer(commandBuffer, indexBuffer, 0, VK_INDEX_TYPE_UINT32);
    // }
}

// Configure how Vulkan reads our Vertex Struct
std::vector<VkVertexInputBindingDescription> VulkanModel::Vertex::getBindingDescriptions() {
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(Vertex);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> VulkanModel::Vertex::getAttributeDescriptions() {
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions(1);

    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(Vertex, position);

    // attributeDescriptions[1].binding = 0;
    // attributeDescriptions[1].location = 1;
    // attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    // attributeDescriptions[1].offset = offsetof(Vertex, color);

    // attributeDescriptions[2].binding = 0;
    // attributeDescriptions[2].location = 2;
    // attributeDescriptions[2].format = VK_FORMAT_R32G32B32_SFLOAT;
    // attributeDescriptions[2].offset = offsetof(Vertex, normal);

    // attributeDescriptions[3].binding = 0;
    // attributeDescriptions[3].location = 3;
    // attributeDescriptions[3].format = VK_FORMAT_R32G32_SFLOAT;
    // attributeDescriptions[3].offset = offsetof(Vertex, uv);

    return attributeDescriptions;
}
}  // namespace rtg