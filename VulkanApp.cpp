#include "VulkanApp.hpp"

#include "MovementController.hpp"
#include "Camera.hpp"
#include "RenderSystem.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <array>
#include <cassert>
#include <chrono>
#include <stdexcept>

namespace rtg{


VulkanApp::VulkanApp() {
  loadGameObjects();
}

VulkanApp::~VulkanApp() {}

void VulkanApp::run() {
    RenderSystem renderSystem{device, vulkanRenderer.getSwapChainRenderPass()};
    Camera camera{};

    auto viewerObject = GameObject::createGameObject();
    MovementController cameraController{};

    auto currentTime = std::chrono::high_resolution_clock::now();
    
    while (!window.shouldClose()) {
        glfwPollEvents();

        auto newTime = std::chrono::high_resolution_clock::now();
        float frameTime =
              std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
        currentTime = newTime;

        cameraController.moveInPlaneXZ(window.getGLFWwindow(), frameTime, viewerObject);
        camera.setViewYXZ(viewerObject.transform.translation, viewerObject.transform.rotation);

        float aspect = vulkanRenderer.getAspectRatio();
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 10.f);

        if (auto commandBuffer = vulkanRenderer.beginFrame()) {
        vulkanRenderer.beginSwapChainRenderPass(commandBuffer);
        renderSystem.renderGameObjects(commandBuffer, gameObjects, camera);
        vulkanRenderer.endSwapChainRenderPass(commandBuffer);
        vulkanRenderer.endFrame();
    }
    }

    vkDeviceWaitIdle(device.getDevice());
}

void VulkanApp::loadGameObjects() {
  std::shared_ptr<VulkanModel> vulkanModel = VulkanModel::createModelFromFile(device, "models/tree.obj");
  auto gameObj = GameObject::createGameObject();
  gameObj.model = vulkanModel;
  gameObj.transform.translation = {.0f, .0f, 4.5f};
  gameObj.transform.scale = {.05f, .05f, .05f};
  gameObjects.push_back(std::move(gameObj));

}
} // namespace rtg