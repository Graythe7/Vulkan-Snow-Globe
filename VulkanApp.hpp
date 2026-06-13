#pragma once

#include "VulkanPipeline.hpp"
#include "VulkanWindow.hpp"

namespace rtg{
class VulkanApp {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  void run();

 private:
    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanPipeline pipeline{"shaders/simple_shader.vert.spv", "shaders/simple_shader.frag.spv"};
};
}