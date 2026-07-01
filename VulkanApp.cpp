#include "VulkanApp.hpp"
#include "MovementController.hpp"
#include "Buffer.hpp"
#include "Camera.hpp"
#include "RenderSystem.hpp"
#include "PointLightSystem.hpp"
#include "GlobeSystem.hpp"
#include "VulkanTexture.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <array>
#include <cassert>
#include <chrono>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>


namespace rtg{

enum class CameraMode { OVERVIEW, NAVIGATION, CLOSE_UP };

struct GlobalUbo {
  glm::mat4 projection{1.f};
  glm::mat4 view{1.f};
  glm::vec4 ambientLightColor{1.f, 1.f, 1.f, .02f};  // w is intensity
  glm::vec3 lightPosition{3.f};
  alignas(16) glm::vec4 lightColor{1.f};  // w is light intensity
};

VulkanApp::VulkanApp() {
  globalPool =
    DescriptorPool::Builder(device)
        .setMaxSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT + 10) // +10 for textures
        .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VulkanSwapchain::MAX_FRAMES_IN_FLIGHT)
        .addPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 10)
        .build();
  loadGameObjects();
}

VulkanApp::~VulkanApp() {
    cleanup();
}

void VulkanApp::cleanup() {
    // Let unique_ptrs automatically destroy the systems
    // The explicit vkDestroyDevice will be called in VulkanDevice's destructor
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

    auto globalSetLayout =
        DescriptorSetLayout::Builder(device)
            .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
            .build();

    auto textureSetLayout =
        DescriptorSetLayout::Builder(device)
            .addBinding(0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
            .build();

    //loadGameObjects();

    std::vector<VkDescriptorSet> globalDescriptorSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT);
    for (int i = 0; i < globalDescriptorSets.size(); i++) {
        auto bufferInfo = uboBuffers[i]->descriptorInfo();
        DescriptorWriter(*globalSetLayout, *globalPool)
            .writeBuffer(0, &bufferInfo)
            .build(globalDescriptorSets[i]);
    }

    std::cout << "Initializing RenderSystem..." << std::endl;
    renderSystem = std::make_unique<RenderSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout());

    std::cout << "Initializing PointLightSystem..." << std::endl;
    pointLightSystem = std::make_unique<PointLightSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout());
    
    std::cout << "Initializing GlobeSystem..." << std::endl;
    globeSystem = std::make_unique<GlobeSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout(),
        textureSetLayout->getDescriptorSetLayout());

    std::cout << "Loading Globe assets..." << std::endl;
    globeSystem->loadGlobe("models/sphere.obj", "textures/sky.png", *textureSetLayout, *globalPool);
    // The default scale is now 100.f for a 200-unit diameter, so no need to set it manually.
    std::cout << "Initialization successful!" << std::endl;
    
    // These will be initialized/reset inside the loop
    Camera camera{};
    CameraMode currentCameraMode;
    auto viewerObject = GameObject::createGameObject();
    GameObject* closeUpTarget = nullptr;
    auto currentTime = std::chrono::high_resolution_clock::now();
    const MovementController cameraController{};
 
    m_resetFlag = true; // Initial reset
 
    while (!window.shouldClose()) {
        if (m_resetFlag) {
            camera = Camera{};
            currentCameraMode = CameraMode::NAVIGATION; // C2 is default
            viewerObject = GameObject::createGameObject();
            // C2: Set initial position for navigation camera near a "tree"
            // We'll just pick the first object from our loaded objects.
            if (!gameObjects.empty()) {
                viewerObject.getTransform().translation = gameObjects.begin()->second.getTransform().translation;
                viewerObject.getTransform().translation.z -= 3.f; // Move back a bit to see it
            } else {
                viewerObject.getTransform().translation.z = -2.5f;
            }
        
            // C3: Select a target for the close-up camera
            closeUpTarget = nullptr;
            // To target a specific object, you can find it by its ID.
            // The IDs are assigned in the order objects are loaded from the config file, starting from 0.
            // For example, to target the second object loaded (ID 1):
            const GameObject::id_t targetId = 1;
            auto it = gameObjects.find(targetId);
            if (it != gameObjects.end()) {
                closeUpTarget = &it->second;
                std::cout << "Close-up camera target (C3) is object ID " << targetId
                          << ", using model: " << closeUpTarget->getModelPath() << std::endl;
            }
            
            currentTime = std::chrono::high_resolution_clock::now();
            m_resetFlag = false;
        }

        glfwPollEvents();
        appController.processInput(*this, window.getGLFWwindow());

        // Camera switching with keys 1/F1, 2/F2, 3/F3
        if (glfwGetKey(window.getGLFWwindow(), GLFW_KEY_1) == GLFW_PRESS ||
            glfwGetKey(window.getGLFWwindow(), GLFW_KEY_F1) == GLFW_PRESS) {
            currentCameraMode = CameraMode::OVERVIEW; // C1
        }
        if (glfwGetKey(window.getGLFWwindow(), GLFW_KEY_2) == GLFW_PRESS ||
            glfwGetKey(window.getGLFWwindow(), GLFW_KEY_F2) == GLFW_PRESS) {
            currentCameraMode = CameraMode::NAVIGATION; // C2
        }
        if ((glfwGetKey(window.getGLFWwindow(), GLFW_KEY_3) == GLFW_PRESS ||
             glfwGetKey(window.getGLFWwindow(), GLFW_KEY_F3) == GLFW_PRESS) && closeUpTarget != nullptr) {
            currentCameraMode = CameraMode::CLOSE_UP; // C3
        }

        const auto newTime = std::chrono::high_resolution_clock::now();
        const float frameTime =
            std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
        currentTime = newTime;

        // Update camera based on mode
        switch (currentCameraMode) {
            case CameraMode::OVERVIEW: // C1
                camera.setViewGlobe({0.f, 0.f, 0.f}, globeSystem->getScale());
                break;
            case CameraMode::NAVIGATION: // C2
                cameraController.moveInPlaneXZ(window.getGLFWwindow(), frameTime, viewerObject);
                camera.setViewYXZ(viewerObject.getTransform().translation, viewerObject.getTransform().rotation);
                break;
            case CameraMode::CLOSE_UP: // C3
                if (closeUpTarget) {
                    camera.setViewCloseUp(*closeUpTarget);
                }
                break;
        }

        const float aspect = vulkanRenderer.getAspectRatio();
        // Increase far plane to ensure the 200-diameter globe is visible
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 220.f); 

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
            
            // Conditional rendering for the globe system
            const glm::vec3 globePosition = {0.f, 0.f, 0.f}; // Assuming globe is at origin
            const float globeScale = globeSystem->getScale(); // The radius of the globe
            const bool cameraIsInsideGlobe = glm::distance(viewerObject.getTransform().translation, globePosition) < globeScale;

            if (cameraIsInsideGlobe) {
                // Render globe first as a background
                globeSystem->render(frameInfo, viewerObject.getTransform().translation);
                renderSystem->renderGameObjects(frameInfo);
                pointLightSystem->render(frameInfo);
            } else {
                // Render opaque objects first, then the translucent globe
                renderSystem->renderGameObjects(frameInfo);
                pointLightSystem->render(frameInfo);
                globeSystem->render(frameInfo, viewerObject.getTransform().translation);
            }

            vulkanRenderer.endSwapChainRenderPass(commandBuffer);
            vulkanRenderer.endFrame();
        }
    }

    vkDeviceWaitIdle(device.getDevice());
}

void VulkanApp::loadGameObjects() {
        std::ifstream configFile("config/objects.cfg");
    if (!configFile.is_open()) {
        throw std::runtime_error("Failed to open objects.cfg.");
    }

    // Read each line from the configuration file
    std::string line;
    while (std::getline(configFile, line)) {
        if (line.empty() || line[0] == '#') { // Support comments and empty lines
            continue;
        }

        std::stringstream ss(line);
        std::string modelPath;
        glm::vec3 translation;
        glm::vec3 scale;

        if (!(ss >> modelPath >> translation.x >> translation.y >> translation.z >> scale.x >> scale.y >> scale.z)) {
            std::cerr << "Error parsing line in objects.cfg: " << line << std::endl;
            continue;
        }

        std::shared_ptr<VulkanModel> vulkanModel = VulkanModel::createModelFromFile(device, modelPath);
        auto gameObject = GameObject::createGameObject();
        gameObject.setModel(vulkanModel);
        gameObject.setModelPath(modelPath);
        auto& transform = gameObject.getTransform();
        transform.translation = translation;
        transform.scale = scale;
        gameObjects.emplace(gameObject.getId(), std::move(gameObject));
    }
}
} // namespace rtg