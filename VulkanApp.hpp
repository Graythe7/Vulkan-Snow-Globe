#pragma once

#include "VulkanDevice.hpp"
//#include "VulkanModel.hpp"
#include "GameObject.hpp"
// #include "VulkanPipeline.hpp"
// #include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanWindow.hpp"

#include <memory>
#include <vector>

namespace rtg{
class VulkanApp {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  VulkanApp();
  ~VulkanApp();

  VulkanApp(const VulkanApp &) = delete;
  VulkanApp &operator=(const VulkanApp &) = delete;

  void run();

 private:
    //void loadModels();
    void loadGameObjects();
    // void createPipelineLayout();
    // void createPipeline();
    // void createCommandBuffers();
    // void freeCommandBuffers();
    // void drawFrame();
    // void recreateSwapChain();
    // void recordCommandBuffer(int imageIndex);
    // void renderGameObjects(VkCommandBuffer commandBuffer);

    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanDevice device{window};

    // std::unique_ptr<VulkanSwapchain> vulkanSwapChain;
    //VulkanSwapchain vulkanSwapChain{device, window.getExtent()};
    // std::unique_ptr<VulkanPipeline> vulkanPipeline;
    // VkPipelineLayout pipelineLayout;
    // std::vector<VkCommandBuffer> commandBuffers;
    //std::unique_ptr<VulkanModel> model;
    VulkanRenderer vulkanRenderer{window, device};
    std::vector<GameObject> gameObjects;
};
} // namespace rtg