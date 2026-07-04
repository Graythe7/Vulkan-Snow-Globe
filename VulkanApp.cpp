#include "VulkanApp.hpp"
#include "MovementController.hpp"
#include "Buffer.hpp"
#include "Camera.hpp"
#include "RenderSystem.hpp"
#include "GlobeSystem.hpp"
#include "DayNightCycleSystem.hpp"
#include "GroundSystem.hpp"
#include "ParticleSystem.hpp"
#include "GlobalUbo.hpp"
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
#include <cstdlib>
#include <ctime>


namespace rtg{

enum class CameraMode { OVERVIEW, NAVIGATION, CLOSE_UP };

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
    try {
        cleanup();
    }
    catch (const std::exception& e) {
        std::cerr << "Exception caught in ~VulkanApp(): " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown exception caught in ~VulkanApp()." << std::endl;
    }
}

void VulkanApp::cleanup() const {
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

    std::vector<VkDescriptorSet> globalDescriptorSets(VulkanSwapchain::MAX_FRAMES_IN_FLIGHT);
    for (int i = 0; i < globalDescriptorSets.size(); i++) {
        const auto bufferInfo = uboBuffers[i]->descriptorInfo();
        DescriptorWriter(*globalSetLayout, *globalPool)
            .writeBuffer(0, &bufferInfo)
            .build(globalDescriptorSets[i]);
    }

    renderSystem = std::make_unique<RenderSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout());
    
    globeSystem = std::make_unique<GlobeSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout(),
        textureSetLayout->getDescriptorSetLayout());

    dayNightCycleSystem = std::make_unique<DayNightCycleSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout(),
        100.f, // Globe radius
        50.f);  // Light distance from the globe center

    groundSystem = std::make_unique<GroundSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout(),
        textureSetLayout->getDescriptorSetLayout());

    particleSystem = std::make_unique<ParticleSystem>(
        device,
        vulkanRenderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout());

    globeSystem->loadGlobe("models/sphere.obj", "textures/sky.png", *textureSetLayout, *globalPool);
    globeSystem->setScale(100.f);

    groundSystem->loadGround("textures/red_soil.png", *textureSetLayout, *globalPool);


    // These will be initialized/reset inside the loop
    Camera camera{};
    CameraMode currentCameraMode;
    auto viewerObject = GameObject::createGameObject();
    GameObject* closeUpTarget = nullptr;
    auto currentTime = std::chrono::high_resolution_clock::now();
    const MovementController cameraController{};

    float fireTriggerTimer = 0.0f;
    const float fireTriggerInterval = 5.0f; // Check every 5 seconds
    srand(time(nullptr)); // Seed random number generator
 
    m_resetFlag = true; // Initial reset
 
    while (!window.shouldClose()) {
        if (m_resetFlag) {
            camera = Camera{};
            currentCameraMode = CameraMode::NAVIGATION; // C2 is default
            viewerObject = GameObject::createGameObject();
            // C2: Set initial position for navigation camera outside the globe.
            TransformComponent viewerTransform = viewerObject.getTransform();
            viewerTransform.translation = { 0.f, 0.f, -150.f };
            viewerObject.setTransform(viewerTransform);
        
            // C3: Select a target for the close-up camera
            closeUpTarget = nullptr;
            // To target a specific object, you can find it by its ID.
            // The IDs are assigned in the order objects are loaded from the config file, starting from 0.
            // For example, to target the second object loaded (ID 1):
            const GameObject::id_t targetId = 2;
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
        appController.processInput(*this, *dayNightCycleSystem, window.getGLFWwindow());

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

        fireTriggerTimer += frameTime;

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
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 500.f); 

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
            dayNightCycleSystem->update(frameTime, ubo);

            // Randomly trigger fire during the day
            if (fireTriggerTimer >= fireTriggerInterval) {
                fireTriggerTimer = 0.0f;
                const float sunIntensity = ubo.sunColor.a;
                // Check for daytime and a 25% chance to trigger fire
                if (sunIntensity > 0.1f && (rand() % 4) == 0) {
                    if (!gameObjects.empty()) {
                        // Pick a random game object
                        auto it = gameObjects.begin();
                        const int randomIndex = rand() % gameObjects.size();
                        std::advance(it, randomIndex);

                        if (it != gameObjects.end()) {
                            const GameObject::id_t randomObjectId = it->first;
                            std::cout << "Randomly setting fire to object ID " << randomObjectId << std::endl;
                            triggerFireOnObject(randomObjectId);
                        }
                    }
                }
            }

            if (closeUpTarget) {
                EnvironmentalState plantState = closeUpTarget->getEnvironmentalState();
                TransformComponent plantTransform = closeUpTarget->getTransform();

                const WeatherType currentWeather = dayNightCycleSystem->getWeather();
                const float sunIntensity = ubo.sunColor.a;

                // 1. Moisture update
                if (currentWeather == WeatherType::RAIN || currentWeather == WeatherType::SNOW) {
                    plantState.moisture += 0.5f * frameTime;
                } else if (sunIntensity > 0.1f) {
                    plantState.moisture -= 0.2f * sunIntensity * frameTime;
                }
                plantState.moisture = glm::clamp(plantState.moisture, 0.0f, 2.0f);

                // 2. Growth update
                if (plantState.moisture > 1.2f && sunIntensity > 0.2f) {
                    plantTransform.scale += glm::vec3(0.1f * frameTime);
                }

                // 3. Burning and shrinking
                const float burnMoistureThreshold = 0.1f;
                const float sunBurnIntensityThreshold = 0.8f;
                if (plantState.moisture < burnMoistureThreshold && sunIntensity > sunBurnIntensityThreshold && currentWeather == WeatherType::CLEAR) {
                    plantState.burnProgress += 0.2f * frameTime;
                } else {
                    plantState.burnProgress -= 0.1f * frameTime;
                }
                plantState.burnProgress = glm::clamp(plantState.burnProgress, 0.0f, 1.0f);

                if (plantState.burnProgress > 0.01f) {
                    plantTransform.scale -= glm::vec3(0.05f * frameTime * plantState.burnProgress);
                    const int particleCount = static_cast<int>(plantState.burnProgress * 20.0f);
                    particleSystem->emitFire(plantTransform.translation, plantTransform.scale.y, particleCount);
                }

                plantTransform.scale = glm::clamp(plantTransform.scale, glm::vec3(0.1f), glm::vec3(3.0f));
            }

            particleSystem->update(
                frameTime,
                dayNightCycleSystem->getWeather(),
                viewerObject.getTransform().translation);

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
                groundSystem->render(frameInfo);
                renderSystem->renderGameObjects(frameInfo);
                dayNightCycleSystem->render(frameInfo, ubo);
                particleSystem->render(frameInfo);
            } else {
                // Render opaque objects first, then the translucent globe
                renderSystem->renderGameObjects(frameInfo);
                groundSystem->render(frameInfo);
                dayNightCycleSystem->render(frameInfo, ubo);
                globeSystem->render(frameInfo, viewerObject.getTransform().translation);
                particleSystem->render(frameInfo);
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

        const std::shared_ptr<VulkanModel> vulkanModel = VulkanModel::createModelFromFile(device, modelPath); auto gameObject = GameObject::createGameObject();
        gameObject.setModel(vulkanModel);
        gameObject.setModelPath(modelPath);
        TransformComponent transform = gameObject.getTransform();
        transform.translation = translation;
        transform.scale = scale;
        gameObject.setTransform(transform);

        gameObjects.emplace(gameObject.getId(), std::move(gameObject));
    }
}

void VulkanApp::triggerFireOnObject(GameObject::id_t objectId) {
    const auto it = gameObjects.find(objectId);
    if (it != gameObjects.end()) {
        const GameObject& obj = it->second;
        const float radius = 2.0f;
        const int count = 200;
        particleSystem->emitFire(obj.getTransform().translation, radius, count);
    }
}

} // namespace rtg