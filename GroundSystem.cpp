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
    VulkanDevice &device, 
    VkRenderPass renderPass, 
    VkDescriptorSetLayout globalSetLayout,
    VkDescriptorSetLayout textureSetLayout)
    : device{device} {
    createPipelineLayout(globalSetLayout, textureSetLayout);
    createPipeline(renderPass);
}

GroundSystem::~GroundSystem() {
    vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
}

void GroundSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(GroundPushConstantData);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout, textureSetLayout};

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create ground pipeline layout!");
    }
}

void GroundSystem::createGroundModel() {
    VulkanModel::Builder builder{};

    builder.vertices = {
        // position             // color              // normal             // uv
        {{-1.0f, 0.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 1.0f, 0.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{ 1.0f, 0.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-1.0f, 0.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}
    };
    builder.indices = {0, 1, 2, 2, 3, 0};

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

    VkDescriptorSet textureDescriptorSet = groundTexture->getDescriptorSet();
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
    modelMatrix = glm::scale(modelMatrix, glm::vec3(100.f));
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