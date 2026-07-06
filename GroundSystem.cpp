#include "GroundSystem.hpp"
#include "VulkanPipeline.hpp" 
#include "VulkanTexture.hpp"
#include "Descriptors.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>
#include <cassert>
#include <vector>

namespace rtg {

struct GroundPushConstantData {
    glm::mat4 modelMatrix{1.f};
    glm::mat4 normalMatrix{1.f};
};

GroundSystem::GroundSystem(
    VulkanDevice& vulkanDevice,
    VkRenderPass renderPass,
    VkDescriptorSetLayout globalSetLayout,
    VkDescriptorSetLayout textureSetLayout)
    : device{ vulkanDevice } {
    createPipelineLayout(globalSetLayout, textureSetLayout);
    createPipeline(renderPass);
}

GroundSystem::~GroundSystem() {
    try {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }
    catch (...) {
        // Destructors must never throw exceptions. 
        // Catching everything prevents unexpected program termination.
    }
}

void GroundSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(GroundPushConstantData);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{ globalSetLayout, textureSetLayout };

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};

    pipelineLayoutInfo.pNext = nullptr;
    pipelineLayoutInfo.flags = 0;
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create ground pipeline layout!");
    }
}

void GroundSystem::createGroundModel() {
    VulkanModel::Builder builder{};
    const int gridSize = 50;
    const float terrainHeightScale = 3.0f;
    const float terrainFrequency = 0.2f;
    const float uvScale = 10.0f;

    for (int i = 0; i <= gridSize; ++i) {
        for (int j = 0; j <= gridSize; ++j) {
            const float x = static_cast<float>(j - gridSize / 2);
            const float z = static_cast<float>(i - gridSize / 2);

            // Calculate height (y-coordinate) using sine waves for simple hills
            const float y = terrainHeightScale * (sin(terrainFrequency * x) * cos(terrainFrequency * z));

            // Calculate normal using partial derivatives for smooth lighting
            const float dYdX = terrainHeightScale * terrainFrequency * cos(terrainFrequency * x) * cos(terrainFrequency * z);
            const float dYdZ = -terrainHeightScale * terrainFrequency * sin(terrainFrequency * x) * sin(terrainFrequency * z);
            glm::vec3 normal = glm::normalize(glm::vec3(-dYdX, 1.0f, -dYdZ));

            builder.vertices.push_back({
                {x, y, z},
                {1.0f, 1.0f, 1.0f},
                normal,
                {static_cast<float>(j) / gridSize * uvScale, static_cast<float>(i) / gridSize * uvScale}
            });
        }
    }

    for (int i = 0; i < gridSize; ++i) {
        for (int j = 0; j < gridSize; ++j) {
            int topLeft = i * (gridSize + 1) + j;
            int topRight = topLeft + 1;
            int bottomLeft = (i + 1) * (gridSize + 1) + j;
            int bottomRight = bottomLeft + 1;

            builder.indices.push_back(topLeft);
            builder.indices.push_back(bottomLeft);
            builder.indices.push_back(topRight);
            builder.indices.push_back(topRight);
            builder.indices.push_back(bottomLeft);
            builder.indices.push_back(bottomRight);
        }
    }

    groundModel = std::make_shared<VulkanModel>(device, builder);
}

void GroundSystem::loadGround(const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool) {
    createGroundModel();
    groundTexture = std::make_unique<VulkanTexture>(device, texturePath);
    groundTexture->buildDescriptorSet(textureSetLayout, pool);
}

void GroundSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

    PipelineConfigInfo pipelineConfig{};
    VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    
    pipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/ground.vert.spv",
        "shaders/ground.frag.spv",
        pipelineConfig);
}

void GroundSystem::render(FrameInfo& frameInfo) const {
    pipeline->bind(frameInfo.commandBuffer);

    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0, 1,
        &frameInfo.globalDescriptorSet,
        0, nullptr);

    const VkDescriptorSet textureDescriptorSet = groundTexture->getDescriptorSet();
    if (textureDescriptorSet == VK_NULL_HANDLE) {
        return;
    }

    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        1, 1,
        &textureDescriptorSet,
        0, nullptr);

    GroundPushConstantData push{};
    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), {0.f, 0.f, 0.f});
    modelMatrix = glm::scale(modelMatrix, glm::vec3(4.f));
    push.modelMatrix = modelMatrix;
    push.normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));

    vkCmdPushConstants(
        frameInfo.commandBuffer,
        pipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        sizeof(GroundPushConstantData),
        &push);

    if (groundModel) {
        groundModel->bind(frameInfo.commandBuffer);
        groundModel->draw(frameInfo.commandBuffer);
    }
}

} // namespace rtg