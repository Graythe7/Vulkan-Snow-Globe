#include "SkyboxSystem.hpp"
#include "VulkanPipeline.hpp" // Make sure to include this
#include "VulkanTexture.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <stdexcept>
#include <cassert>

namespace rtg {

struct SkyboxPushConstantData {
    glm::mat4 modelMatrix{1.f};
};

SkyboxSystem::SkyboxSystem(
    VulkanDevice &device, 
    VkRenderPass renderPass, 
    VkDescriptorSetLayout globalSetLayout,
    VkDescriptorSetLayout textureSetLayout)
    : device{device} {
    createPipelineLayout(globalSetLayout, textureSetLayout);
    createPipeline(renderPass);
}

SkyboxSystem::~SkyboxSystem() {
    vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
}

void SkyboxSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(SkyboxPushConstantData);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout, textureSetLayout};

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create skybox pipeline layout!");
    }
}

void SkyboxSystem::loadSkybox(const std::string& modelPath, const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool) {
    skyboxModel = VulkanModel::createModelFromFile(device, modelPath);
    skyboxTexture = std::make_unique<VulkanTexture>(device, texturePath);
    skyboxTexture->buildDescriptorSet(textureSetLayout, pool);
}

void SkyboxSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

    PipelineConfigInfo pipelineConfig{};
    VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.depthStencilInfo.depthWriteEnable = VK_FALSE;
    pipelineConfig.depthStencilInfo.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    
    // Inside pipeline
    pipelineConfig.rasterizationInfo.cullMode = VK_CULL_MODE_FRONT_BIT; // Render inside of the sphere
    insidePipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/skybox.vert.spv",
        "shaders/skybox.frag.spv",
        pipelineConfig);

    // Outside pipeline
    pipelineConfig.rasterizationInfo.cullMode = VK_CULL_MODE_BACK_BIT; // Render outside of the sphere
    outsidePipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/skybox.vert.spv",
        "shaders/skybox.frag.spv",
        pipelineConfig);
}

void SkyboxSystem::setScale(float scale) {
    m_scale = scale;
}

void SkyboxSystem::setPosition(const glm::vec3& position) {
    m_position = position;
}

void SkyboxSystem::render(FrameInfo& frameInfo, const glm::vec3& cameraPosition) const {
    if (glm::distance(cameraPosition, m_position) < m_scale) {
        insidePipeline->bind(frameInfo.commandBuffer);
    } else {
        outsidePipeline->bind(frameInfo.commandBuffer);
    }

    // Bind descriptor set 0 (Global UBO)
    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0, 1,
        &frameInfo.globalDescriptorSet,
        0, nullptr);

    // Bind descriptor set 1 (Texture)
    // This part assumes GameObject has a way to get its texture descriptor set
    VkDescriptorSet textureDescriptorSet = skyboxTexture->getDescriptorSet();
    if (textureDescriptorSet == VK_NULL_HANDLE) {
        // Don't render if the globe doesn't have a texture set.
        // This could be changed to a default texture later.
        return;
    }

    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        1, 1,
        &textureDescriptorSet,
        0, nullptr);

    // Push constants
    SkyboxPushConstantData push{};
    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), m_position);
    modelMatrix = glm::scale(modelMatrix, glm::vec3(m_scale));
    push.modelMatrix = modelMatrix;

    vkCmdPushConstants(
        frameInfo.commandBuffer,
        pipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT,
        0,
        sizeof(SkyboxPushConstantData),
        &push);

    // Bind model and draw
    if (skyboxModel) {
        skyboxModel->bind(frameInfo.commandBuffer);
        skyboxModel->draw(frameInfo.commandBuffer);
    }
}

} // namespace rtg
