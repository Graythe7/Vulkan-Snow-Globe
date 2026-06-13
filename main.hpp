//#pragma once

//#include "VulkanWindow.hpp"
// #include "VulkanDevice.hpp"
// #include "VulkanSwapchain.hpp"
// #include "VulkanRenderer.hpp"
// #include "VulkanPipeline.hpp"
// #include "VulkanModel.hpp"
// #include "Camera.hpp"
// #include "GameObject.hpp" 
// #include "ObjLoader.hpp"

// #include <stdexcept>
// #include <iostream>
// #include <memory>
// #include <vector>
// #include <unordered_map>
// #include <fstream>
// #include <sstream>

// #define GLM_FORCE_RADIANS
// #define GLM_FORCE_DEPTH_ZERO_TO_ONE
// #include <glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>

// Add an identical struct in C++ so the CPU knows how large the data is
// struct SimplePushConstantData {
//     glm::mat4 transform{ 1.f }; // Identity matrix
// };

// class VulkanApp {
// public:
//     // VulkanApp();
//     // ~VulkanApp();

//     void run();

// private:
//     VulkanWindow window{ 800, 600, "Start from beginning! Tutorial1" };
    // VulkanDevice device{ window };

    // // Stored as pointers to safely destroy and recreate them on the fly
    // std::unique_ptr<VulkanSwapchain> swapchain;
    // std::unique_ptr<VulkanRenderer> renderer;
    // std::unique_ptr<VulkanPipeline> pipeline;
    // std::unordered_map<std::string, std::shared_ptr<VulkanModel>> modelCache;
    // std::vector<GameObject> gameObjects;
    // VkPipelineLayout pipelineLayout;

    // void recreateSwapchain();
    // void createPipelineLayout();
    // void createPipeline();
    // void loadScene(const std::string& filepath);
    // void mainLoop();
//};