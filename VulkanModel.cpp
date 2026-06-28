#include "VulkanModel.hpp"
#include "ObjLoader.hpp"

#include <array>
#include <cstring>
#include <stdexcept>
#include <cassert>
#include <unordered_map>
#include <iostream>

namespace rtg {

    VulkanModel::VulkanModel(VulkanDevice& device, const VulkanModel::Builder& builder)
        : targetDevice(device) {
        createVertexBuffers(builder.vertices);
        createIndexBuffers(builder.indices);
    }

    std::unique_ptr<VulkanModel> VulkanModel::createModelFromFile(
        VulkanDevice& device, const std::string& filepath) {
        Builder builder{};
        builder.loadModel(filepath);
        return std::make_unique<VulkanModel>(device, builder);
    }

    void VulkanModel::createVertexBuffers(const std::vector<Vertex>& vertices) {
        vertexCount = static_cast<uint32_t>(vertices.size());
        assert(vertexCount >= 3 && "Vertex count must be at least 3");
        const VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;
        const uint32_t vertexSize = sizeof(vertices[0]);

        Buffer stagingBuffer(
            targetDevice,
            vertexSize,
            vertexCount,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        );

        stagingBuffer.map();
        stagingBuffer.writeToBuffer(static_cast<const void*>(vertices.data()));

        vertexBuffer = std::make_unique<Buffer>(
            targetDevice,
            vertexSize,
            vertexCount,
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        targetDevice.copyBuffer(stagingBuffer.getBuffer(), vertexBuffer->getBuffer(), bufferSize);
    }

    void VulkanModel::createIndexBuffers(const std::vector<uint32_t>& indices) {
        indexCount = static_cast<uint32_t>(indices.size());
        hasIndexBuffer = indexCount > 0;

        if (!hasIndexBuffer) {
            return;
        }

        const VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;
        const uint32_t indexSize = sizeof(indices[0]);

        Buffer stagingBuffer(
            targetDevice,
            indexSize,
            indexCount,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        );

        stagingBuffer.map();
        stagingBuffer.writeToBuffer(static_cast<const void*>(indices.data()));

        indexBuffer = std::make_unique<Buffer>(
            targetDevice,
            indexSize,
            indexCount,
            VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        targetDevice.copyBuffer(stagingBuffer.getBuffer(), indexBuffer->getBuffer(), bufferSize);
    }

    void VulkanModel::draw(VkCommandBuffer commandBuffer) const {
        if (hasIndexBuffer) {
            vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0, 0, 0);
        }
        else {
            vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
        }
    }

    void VulkanModel::bind(VkCommandBuffer commandBuffer) const {
        std::array<VkBuffer, 1> buffers = { vertexBuffer->getBuffer() };
        std::array<VkDeviceSize, 1> offsets = { 0 };

        vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers.data(), offsets.data());

        if (hasIndexBuffer) {
            vkCmdBindIndexBuffer(commandBuffer, indexBuffer->getBuffer(), 0, VK_INDEX_TYPE_UINT32);
        }
    }

    std::vector<VkVertexInputBindingDescription> VulkanModel::Vertex::getBindingDescriptions() {
        std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
        bindingDescriptions[0].binding = 0;
        bindingDescriptions[0].stride = sizeof(Vertex);
        bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        return bindingDescriptions;
    }

    std::vector<VkVertexInputAttributeDescription> VulkanModel::Vertex::getAttributeDescriptions() {
        std::vector<VkVertexInputAttributeDescription> attributeDescriptions{};

        attributeDescriptions.push_back({ 0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, position) });
        attributeDescriptions.push_back({ 1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, color) });
        attributeDescriptions.push_back({ 2, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, normal) });
        attributeDescriptions.push_back({ 3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv) });

        return attributeDescriptions;
    }

    void VulkanModel::Builder::loadModel(const std::string& filepath) {
        rtg::ObjModelData loadedData;
        std::string errorMsg;

        if (!rtg::ObjLoader::loadModel(filepath, loadedData, errorMsg)) {
            std::cerr << "ObjLoader Error: " << errorMsg << std::endl;
            return;
        }

        vertices.clear();
        indices.clear();

        for (const auto& loadedVertex : loadedData.vertices) {
            VulkanModel::Vertex vertex{};
            vertex.position = loadedVertex.position;
            vertex.color = loadedVertex.color;
            vertex.normal = loadedVertex.normal;
            vertex.uv = loadedVertex.uv;
            vertices.push_back(vertex);
        }

        indices = loadedData.indices;
    }

} // namespace rtg