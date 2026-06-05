#pragma once

//***********************************
// VulkanModel.hpp
// A class to represent a 3D model in Vulkan
// Contains vertex data and manages Vulkan buffers for rendering
//***********************************

#include "VulkanDevice.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <vector>
#include <vulkan/vulkan.h>

class VulkanModel {
public:
    struct Vertex {
        glm::vec3 position; 
        glm::vec3 color;
        glm::vec3 normal;   // Added for shading
        glm::vec2 uv;       // Added for textures

        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
    };

    VulkanModel(VulkanDevice& device, const std::vector<Vertex>& vertices);
    ~VulkanModel();

    VulkanModel(const VulkanModel&) = delete;
    VulkanModel& operator=(const VulkanModel&) = delete;

    void bind(VkCommandBuffer commandBuffer);
    void draw(VkCommandBuffer commandBuffer);

private:
    VulkanDevice& device;

    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    uint32_t vertexCount;

    void createVertexBuffers(const std::vector<Vertex>& vertices);
};