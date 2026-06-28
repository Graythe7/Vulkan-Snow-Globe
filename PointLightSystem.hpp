#pragma once

#include "Camera.hpp"
#include "VulkanDevice.hpp"
#include "FrameInfo.hpp"
#include "GameObject.hpp"
#include "VulkanPipeline.hpp"

#include <memory>
#include <vector>

namespace rtg {
class PointLightSystem final  {
 public:
  PointLightSystem(
      VulkanDevice &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
  ~PointLightSystem();

  PointLightSystem(const PointLightSystem &) = delete;
  PointLightSystem &operator=(const PointLightSystem &) = delete;

  void render(FrameInfo& frameInfo) const;

 private:
  void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
  void createPipeline(VkRenderPass renderPass);

  VulkanDevice &vulkanDevice;

  std::unique_ptr<VulkanPipeline> vulkanPipeline;
  VkPipelineLayout pipelineLayout;
};
}   // namespace rtg