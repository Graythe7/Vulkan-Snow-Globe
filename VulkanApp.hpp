#pragma once

#include "Descriptors.hpp"
#include "VulkanDevice.hpp"
#include "GameObject.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanWindow.hpp"
#include "VulkanTexture.hpp"
#include "AppController.hpp"

#include <memory>
#include <vector>

namespace rtg{

// Forward declarations to resolve undeclared identifier errors
class RenderSystem;
class PointLightSystem;
class GlobeSystem;
class DayNightCycleSystem;

class VulkanApp final {
 public:
  static constexpr int WIDTH = 800;
  static constexpr int HEIGHT = 600;

  VulkanApp();
  ~VulkanApp();

  VulkanApp(const VulkanApp &) = delete;
  VulkanApp &operator=(const VulkanApp &) = delete;

  void run();
  void reset() { m_resetFlag = true; }

 private:
    void loadGameObjects();
    void cleanup();

    VulkanWindow window{WIDTH, HEIGHT, "Vulkan App"};
    VulkanDevice device{window};

    VulkanRenderer vulkanRenderer{window, device};

    // order of declarations matters
    std::unique_ptr<DescriptorPool> globalPool{};
    GameObject::Map gameObjects{};

    // FIX: Make render systems members of the class
    std::unique_ptr<RenderSystem> renderSystem;
    std::unique_ptr<PointLightSystem> pointLightSystem;
    std::unique_ptr<GlobeSystem> globeSystem;
    std::unique_ptr<DayNightCycleSystem> dayNightCycleSystem;

    AppController appController{};
    bool m_resetFlag = false;
};
} // namespace rtg