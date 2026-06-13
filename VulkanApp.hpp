#pragma once

#include "VulkanWindow.hpp"

namespace rtg{
class VulkanApp {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  void run();

 private:
    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
};
}