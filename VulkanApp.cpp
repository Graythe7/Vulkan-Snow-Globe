#include "VulkanApp.hpp"

#include "MovementController.hpp"
#include "Buffer.hpp"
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

struct GlobalUbo {
  glm::mat4 projectionView{1.f};
  glm::vec3 lightDirection = glm::normalize(glm::vec3{1.f, -3.f, -1.f});
};

VulkanApp::VulkanApp() {
  globalPool =
    DescriptorPool::Builder(device)
        .setMaxSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT)
        .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VulkanSwapchain::MAX_FRAMES_IN_FLIGHT)
        .build();
  loadGameObjects();
}

VulkanApp::~VulkanApp() {}

void VulkanApp::run() {
    std::vector<std::unique_ptr<Buffer>> uboBuffers(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT);
      for (int i = 0; i < uboBuffers.size(); i++) {
      uboBuffers[i] = std::make_unique<Buffer>(
          device,
          sizeof(GlobalUbo),
          1,
          VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
      uboBuffers[i]->map();
    }

    //RenderSystem renderSystem{device, vulkanRenderer.getSwapChainRenderPass()};
    auto globalSetLayout =
      DescriptorSetLayout::Builder(device)
          .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT)
          .build();

      std::vector<VkDescriptorSet> globalDescriptorSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT);
      for (int i = 0; i < globalDescriptorSets.size(); i++) {
        auto bufferInfo = uboBuffers[i]->descriptorInfo();
        DescriptorWriter(*globalSetLayout, *globalPool)
          .writeBuffer(0, &bufferInfo)
          .build(globalDescriptorSets[i]);
      }     

    RenderSystem renderSystem{
      device,
      vulkanRenderer.getSwapChainRenderPass(),
      globalSetLayout->getDescriptorSetLayout()};
    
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
          int frameIndex = vulkanRenderer.getFrameIndex();
          FrameInfo frameInfo{
            frameIndex,
            frameTime,
            commandBuffer,
            camera,
            globalDescriptorSets[frameIndex]};

          // update
          GlobalUbo ubo{};
          ubo.projectionView = camera.getProjection() * camera.getView();
          uboBuffers[frameIndex]->writeToBuffer(&ubo);
          uboBuffers[frameIndex]->flush();

          // render
          vulkanRenderer.beginSwapChainRenderPass(commandBuffer);
          renderSystem.renderGameObjects(frameInfo, gameObjects);
          vulkanRenderer.endSwapChainRenderPass(commandBuffer);
          vulkanRenderer.endFrame();
    }
    }

    vkDeviceWaitIdle(device.getDevice());
}

void VulkanApp::loadGameObjects() {
  std::shared_ptr<VulkanModel> vulkanModel = 
    VulkanModel::createModelFromFile(device, "models/tree.obj");
  auto tree = GameObject::createGameObject();
  tree.model = vulkanModel;
  tree.transform.translation = {.2f, .0f, 4.5f};
  tree.transform.scale = {.05f, .05f, .05f};
  gameObjects.push_back(std::move(tree));

  vulkanModel = VulkanModel::createModelFromFile(device, "models/colored_cube.obj");
  auto coloredCube = GameObject::createGameObject();
  coloredCube.model = vulkanModel;
  coloredCube.transform.translation = {1.5f, 0.7f, 4.5f};
  coloredCube.transform.scale = {.1f, .1f, .1f};
  gameObjects.push_back(std::move(coloredCube));

  vulkanModel = VulkanModel::createModelFromFile(device, "models/ground.obj");
  auto ground = GameObject::createGameObject();
  ground.model = vulkanModel;
  ground.transform.translation = {.0f, .0f, 4.5f};
  ground.transform.scale = {.025f, .025f, .025f};
  gameObjects.push_back(std::move(ground));
}
} // namespace rtg