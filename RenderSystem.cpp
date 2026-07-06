#include "RenderSystem.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <array>
#include <cassert>
#include <stdexcept>

namespace rtg {

struct SimplePushConstantData {
    glm::mat4 modelMatrix{1.f};
    glm::mat4 normalMatrix{1.f};
};


RenderSystem::RenderSystem(
    VulkanDevice& vulkanDevice, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout)
    : device{ vulkanDevice } {
    createPipelineLayout(globalSetLayout);
    createPipeline(renderPass);
}

RenderSystem::~RenderSystem() {
    try {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }
    catch (const std::exception& e) {
        // Log the error if you have a logging framework, or leave it to fail silently 
        // to prevent crashing during cleanup.
    }
    catch (...) {
        // Catch-all to fully guarantee noexcept behavior
    }
}

void RenderSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout) {
  VkPushConstantRange pushConstantRange{};
  pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
  pushConstantRange.offset = 0;
  pushConstantRange.size = sizeof(SimplePushConstantData);

  std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

  VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
  pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
  pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
  pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
  pipelineLayoutInfo.pushConstantRangeCount = 1;
  pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
  if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) !=
      VK_SUCCESS) {
    throw std::runtime_error("failed to create pipeline layout!");
  }
}

void RenderSystem::createPipeline(VkRenderPass renderPass) {
  assert(pipelineLayout != nullptr && "Cannot create RenderSystem pipeline before pipeline layout");

  PipelineConfigInfo pipelineConfig{};
  VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
  pipelineConfig.renderPass = renderPass;
  pipelineConfig.pipelineLayout = pipelineLayout;
  pipeline = std::make_unique<VulkanPipeline>(
      device,
      "shaders/phong_shading.vert.spv",
      "shaders/phong_shading.frag.spv",
      pipelineConfig);
}

void RenderSystem::renderGameObjects(
    FrameInfo& frameInfo) const {
    pipeline->bind(frameInfo.commandBuffer);

    //auto projectionView = frameInfo.camera.getProjection() * frameInfo.camera.getView();
    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0,
        1,
        &frameInfo.globalDescriptorSet,
        0,
        nullptr);

    for (auto& kv : frameInfo.gameObjects) {
        auto& obj = kv.second;
        if (obj.getModel() == nullptr) continue;
        // obj.getTransform().rotation.y = glm::mod(obj.getTransform().rotation.y + 0.01f, glm::two_pi<float>());
        // obj.getTransform().rotation.x = glm::mod(obj.getTransform().rotation.x + 0.005f, glm::two_pi<float>());

        SimplePushConstantData push{};
        const auto modelMatrix = obj.getTransform().mat4();
        push.modelMatrix = modelMatrix;
        push.normalMatrix = obj.getTransform().normalMatrix();

        vkCmdPushConstants(
        frameInfo.commandBuffer,
        pipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        sizeof(SimplePushConstantData),
        &push);
        obj.getModel()->bind(frameInfo.commandBuffer);
        obj.getModel()->draw(frameInfo.commandBuffer);
    }
}
} // namespace rtg