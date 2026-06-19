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
    void loadGameObjects();

    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanDevice device{window};

    VulkanRenderer vulkanRenderer{window, device};
    std::vector<GameObject> gameObjects;
};
} // namespace rtg