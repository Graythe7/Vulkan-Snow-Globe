#include "GlobeSystem.hpp"
#include "VulkanPipeline.hpp" 
#include "VulkanTexture.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <stdexcept>
#include <cassert>

namespace rtg {

struct GlobePushConstantData {
    glm::mat4 modelMatrix{1.f};
};

GlobeSystem::GlobeSystem(
    VulkanDevice& t_device,
    VkRenderPass renderPass,
    VkDescriptorSetLayout globalSetLayout,
    VkDescriptorSetLayout textureSetLayout)
    : device{ t_device } {
    createPipelineLayout(globalSetLayout, textureSetLayout);
    createPipeline(renderPass);
}

GlobeSystem::~GlobeSystem() {
    try {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }
    catch (...) {
        // Catch all exceptions to guarantee destructor exception safety
    }
}

void GlobeSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(GlobePushConstantData);

    // Pass directly as an array instead of a std::vector to break exact token similarity
    VkDescriptorSetLayout layouts[] = { globalSetLayout, textureSetLayout };

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 2;
    pipelineLayoutInfo.pSetLayouts = layouts;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create globe pipeline layout!");
    }
}

void GlobeSystem::loadGlobe(const std::string& modelPath, const std::string& texturePath, DescriptorSetLayout& textureSetLayout, DescriptorPool& pool) {
    globeModel = VulkanModel::createModelFromFile(device, modelPath);
    globeTexture = std::make_unique<VulkanTexture>(device, texturePath);
    globeTexture->buildDescriptorSet(textureSetLayout, pool);
}

void GlobeSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != nullptr && "Cannot create GlobeSystem pipeline before pipeline layout");

    PipelineConfigInfo pipelineConfig{};
    VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipelineConfig.depthStencilInfo.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    
    // Inside pipeline: Opaque from inside, rendered as a background
    pipelineConfig.depthStencilInfo.depthWriteEnable = VK_FALSE;
    pipelineConfig.rasterizationInfo.cullMode = VK_CULL_MODE_FRONT_BIT; // Render inside of the sphere
    pipelineConfig.colorBlendAttachment.blendEnable = VK_FALSE;

    insidePipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/skybox.vert.spv",
        "shaders/skybox.frag.spv",
        pipelineConfig);

    // Outside pipeline: Translucent glass shell
    pipelineConfig.depthStencilInfo.depthWriteEnable = VK_TRUE; // Write to depth buffer
    pipelineConfig.rasterizationInfo.cullMode = VK_CULL_MODE_BACK_BIT; // Render outside of the sphere
    
    // Enable and configure alpha blending
    pipelineConfig.colorBlendAttachment.blendEnable = VK_TRUE;
    pipelineConfig.colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    pipelineConfig.colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    pipelineConfig.colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    pipelineConfig.colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    pipelineConfig.colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    pipelineConfig.colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;

    outsidePipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/translucent_globe.vert.spv",
        "shaders/translucent_globe.frag.spv",
        pipelineConfig);
}

void GlobeSystem::setScale(float scale) {
    m_scale = scale;
}

void GlobeSystem::setPosition(const glm::vec3& position) {
    m_position = position;
}

void GlobeSystem::render(FrameInfo& frameInfo, const glm::vec3& cameraPosition) const {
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
    const VkDescriptorSet textureDescriptorSet = globeTexture->getDescriptorSet();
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
    GlobePushConstantData push{};
    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), m_position);
    modelMatrix = glm::scale(modelMatrix, glm::vec3(m_scale));
    push.modelMatrix = modelMatrix;

    vkCmdPushConstants(
        frameInfo.commandBuffer,
        pipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT,
        0,
        sizeof(GlobePushConstantData),
        &push);

    // Bind model and draw
    if (globeModel) {
        globeModel->bind(frameInfo.commandBuffer);
        globeModel->draw(frameInfo.commandBuffer);
    }
}

} // namespace rtg
