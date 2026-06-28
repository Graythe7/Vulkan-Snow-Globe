#include "VulkanApp.hpp"

#include "MovementController.hpp"
#include "Buffer.hpp"
#include "Camera.hpp"
#include "RenderSystem.hpp"
#include "PointLightSystem.hpp"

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
  glm::mat4 projection{1.f};
  glm::mat4 view{1.f};
  glm::vec4 ambientLightColor{1.f, 1.f, 1.f, .02f};  // w is intensity
  glm::vec3 lightPosition{1.f};
  alignas(16) glm::vec4 lightColor{1.f};  // w is light intensity
};

VulkanApp::VulkanApp() {
  globalPool =
    DescriptorPool::Builder(device)
        .setMaxSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT)
        .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VulkanSwapchain::MAX_FRAMES_IN_FLIGHT)
        .build();
  loadGameObjects();
}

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
          .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
          .build();

      std::vector<VkDescriptorSet> globalDescriptorSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT);
      for (int i = 0; i < globalDescriptorSets.size(); i++) {
        const auto bufferInfo = uboBuffers[i]->descriptorInfo();
        DescriptorWriter(*globalSetLayout, *globalPool)
          .writeBuffer(0, &bufferInfo)
          .build(globalDescriptorSets[i]);
      }     

      const RenderSystem renderSystem{
      device,
      vulkanRenderer.getSwapChainRenderPass(),
      globalSetLayout->getDescriptorSetLayout()};

      const PointLightSystem pointLightSystem{
      device,
      vulkanRenderer.getSwapChainRenderPass(),
      globalSetLayout->getDescriptorSetLayout()};
    
    Camera camera{};

    auto viewerObject = GameObject::createGameObject();
    auto viewerTransform = viewerObject.getTransform();
    viewerTransform.translation.z = -2.5f;
    viewerObject.setTransform(viewerTransform);
    
    const MovementController cameraController{};

    auto currentTime = std::chrono::high_resolution_clock::now();
    
    while (!window.shouldClose()) {
        glfwPollEvents();

        const auto newTime = std::chrono::high_resolution_clock::now();
        const float frameTime =
              std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
        currentTime = newTime;

        cameraController.moveInPlaneXZ(window.getGLFWwindow(), frameTime, viewerObject);
        camera.setViewYXZ(viewerObject.getTransform().translation, viewerObject.getTransform().rotation);

        const float aspect = vulkanRenderer.getAspectRatio();
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 100.f);

        if (const auto commandBuffer = vulkanRenderer.beginFrame()) {
          const int frameIndex = vulkanRenderer.getFrameIndex();
          FrameInfo frameInfo{
            frameIndex,
            frameTime,
            commandBuffer,
            camera,
            globalDescriptorSets[frameIndex],
            gameObjects};

          // update
          GlobalUbo ubo{};
          ubo.projection = camera.getProjection();
          ubo.view = camera.getView();
          uboBuffers[frameIndex]->writeToBuffer(&ubo);
          uboBuffers[frameIndex]->flush();

          // render
          vulkanRenderer.beginSwapChainRenderPass(commandBuffer);
          renderSystem.renderGameObjects(frameInfo);
          pointLightSystem.render(frameInfo);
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
  tree.setModel(vulkanModel);
  auto treeTransform = tree.getTransform();
  treeTransform.translation = { .2f, .0f, .0f };
  treeTransform.scale = { .05f, .05f, .05f };
  tree.setTransform(treeTransform);
  gameObjects.emplace(tree.getId(), std::move(tree));

  vulkanModel = VulkanModel::createModelFromFile(device, "models/colored_cube.obj");
  auto coloredCube = GameObject::createGameObject();
  coloredCube.setModel(vulkanModel);
  auto cubeTransform = coloredCube.getTransform();
  cubeTransform.translation = { 1.5f, 0.7f, .0f };
  cubeTransform.scale = { .1f, .1f, .1f };
  coloredCube.setTransform(cubeTransform);
  gameObjects.emplace(coloredCube.getId(), std::move(coloredCube));

  vulkanModel = VulkanModel::createModelFromFile(device, "models/ground.obj");
  auto ground = GameObject::createGameObject();
  ground.setModel(vulkanModel);
  auto groundTransform = ground.getTransform();
  groundTransform.translation = { .0f, .0f, .0f };
  groundTransform.scale = { .025f, .025f, .025f };
  ground.setTransform(groundTransform);
  gameObjects.emplace(ground.getId(), std::move(ground));
}
} // namespace rtg