#include "VulkanApp.hpp"
#include "RenderSystem.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <array>
#include <cassert>
#include <stdexcept>

namespace rtg{


VulkanApp::VulkanApp() {
  loadGameObjects();
}

VulkanApp::~VulkanApp() {}

void VulkanApp::run() {
    RenderSystem renderSystem{device, vulkanRenderer.getSwapChainRenderPass()};
    
    while (!window.shouldClose()) {
        glfwPollEvents();
        //drawFrame();
        if (auto commandBuffer = vulkanRenderer.beginFrame()) {
        vulkanRenderer.beginSwapChainRenderPass(commandBuffer);
        renderSystem.renderGameObjects(commandBuffer, gameObjects);
        vulkanRenderer.endSwapChainRenderPass(commandBuffer);
        vulkanRenderer.endFrame();
    }
    }

    vkDeviceWaitIdle(device.getDevice());
}

void VulkanApp::loadGameObjects() {
  std::vector<VulkanModel::Vertex> vertices{
      {{0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
      {{0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
      {{-0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}}};
      
  auto model = std::make_shared<VulkanModel>(device, vertices);

  auto triangle = GameObject::createGameObject();
  triangle.model = model;
  triangle.color = {.1f, .8f, .1f};
  triangle.transform2d.translation.x = .2f;
  triangle.transform2d.scale = {2.f, .5f};
  triangle.transform2d.rotation = .25f * glm::two_pi<float>();

  gameObjects.push_back(std::move(triangle));
}
} // namespace rtg