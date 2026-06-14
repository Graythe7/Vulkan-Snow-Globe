#pragma once

//***********************************
// VulkanModel.hpp
// A class to represent a 3D model in Vulkan
// Contains vertex data and manages Vulkan buffers for rendering
// Binds and draws itself using provided command buffers
//***********************************

#include "VulkanDevice.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <vector>

namespace rtg {
class VulkanModel {
public:
    struct Vertex {
        glm::vec3 position;
        glm::vec3 color;
        glm::vec3 normal;
        glm::vec2 uv;

        // Custom Equality Operator to resolve key collisions in std::unordered_map
        bool operator==(const Vertex& other) const {
            return position == other.position &&
                color == other.color &&
                normal == other.normal &&
                uv == other.uv;
        }

        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
    };

    VulkanModel(VulkanDevice& device, const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
    ~VulkanModel();

    VulkanModel(const VulkanModel&) = delete;
    VulkanModel& operator=(const VulkanModel&) = delete;

    // Binds the model's vertex and index buffers to the provided command buffer
    void bind(VkCommandBuffer commandBuffer);
    void draw(VkCommandBuffer commandBuffer);

private:
    void createVertexBuffers(const std::vector<Vertex>& vertices);
    void createIndexBuffers(const std::vector<uint32_t>& indices); 

    VulkanDevice& device;

    // Vertex Buffer Handles
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    uint32_t vertexCount;

    // Index Buffer Handles
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    uint32_t indexCount;
    bool hasIndexBuffer{ false }; // High cohesive flag to safely allow unindexed models if needed
};

} // namespace rtg