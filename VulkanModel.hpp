#pragma once

#include "Buffer.hpp"
#include "VulkanDevice.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <memory>
#include <vector>

namespace rtg {
class VulkanModel final {
public:
    struct Vertex {
        glm::vec3 position{};
        glm::vec3 color{};
        glm::vec3 normal{};
        glm::vec2 uv{};

        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
    };

    struct Builder {
        std::vector<Vertex> vertices{};
        std::vector<uint32_t> indices{};

        void loadModel(const std::string &filepath);
    };

    VulkanModel(VulkanDevice& device, const VulkanModel::Builder& builder);
    ~VulkanModel() = default;

    VulkanModel(const VulkanModel&) = delete;
    VulkanModel& operator=(const VulkanModel&) = delete;

    static std::unique_ptr<VulkanModel> createModelFromFile(
        VulkanDevice& device, const std::string& filepath);

    // Binds the model's vertex and index buffers to the provided command buffer
    void bind(VkCommandBuffer commandBuffer) const;
    void draw(VkCommandBuffer commandBuffer) const;

private:
    void createVertexBuffers(const std::vector<Vertex>& vertices);
    void createIndexBuffers(const std::vector<uint32_t> &indices);

    VulkanDevice& targetDevice;

    // Vertex Buffer Handles
    std::unique_ptr<Buffer> vertexBuffer;
    uint32_t vertexCount;

    // Index Buffer Handles
    bool hasIndexBuffer = false;
    std::unique_ptr<Buffer> indexBuffer;
    uint32_t indexCount;
};

inline bool operator==(const VulkanModel::Vertex& left, const VulkanModel::Vertex& right) {
    return left.position == right.position &&
        left.color == right.color &&
        left.normal == right.normal &&
        left.uv == right.uv;
}

} // namespace rtg