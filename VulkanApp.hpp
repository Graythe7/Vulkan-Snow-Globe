#pragma once

#include "Descriptors.hpp"
#include "VulkanDevice.hpp"
#include "GameObject.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanWindow.hpp"
#include "VulkanTexture.hpp"

#include <memory>
#include <vector>

namespace rtg{

// Forward declarations to resolve undeclared identifier errors
class RenderSystem;
class PointLightSystem;
class SkyboxSystem;

class VulkanApp final {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  VulkanApp();
  ~VulkanApp();

  VulkanApp(const VulkanApp &) = delete;
  VulkanApp &operator=(const VulkanApp &) = delete;

  void run();

 private:
    void loadGameObjects(DescriptorSetLayout& textureSetLayout);

    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanDevice device{window};

    VulkanRenderer vulkanRenderer{window, device};

    // order of declarations matters
    std::unique_ptr<DescriptorPool> globalPool{};
    GameObject::Map gameObjects{};
    GameObject globe = GameObject::createGameObject();
    std::vector<std::unique_ptr<VulkanTexture>> textures; 

    // FIX: Make render systems members of the class
    std::unique_ptr<RenderSystem> renderSystem;
    std::unique_ptr<PointLightSystem> pointLightSystem;
    std::unique_ptr<SkyboxSystem> skyboxSystem;
};
} // namespace rtg