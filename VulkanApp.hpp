#pragma once

#include "Descriptors.hpp"
#include "VulkanDevice.hpp"
#include "GameObject.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanWindow.hpp"

#include <memory>
#include <vector>

namespace rtg{
class VulkanApp final {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  VulkanApp();
  ~VulkanApp() = default;

  VulkanApp(const VulkanApp &) = delete;
  VulkanApp &operator=(const VulkanApp &) = delete;

  void run();

 private:
    void loadGameObjects();

    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanDevice device{window};

    VulkanRenderer vulkanRenderer{window, device};

    // order of declarations matters
    std::unique_ptr<DescriptorPool> globalPool{};
    GameObject::Map gameObjects{};
};
} // namespace rtg