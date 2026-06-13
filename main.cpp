//#include "main.hpp"
#include "VulkanApp.hpp"

// std
#include <cstdlib>
#include <iostream>
#include <stdexcept>

// VulkanApp::VulkanApp(){

//     while (!window.shouldClose()) {
//         glfwPollEvents();
//     }

//     Initialize pointers
//     swapchain = std::make_unique<VulkanSwapchain>(device, VkExtent2D{ 800, 600 });
//     renderer = std::make_unique<VulkanRenderer>(device, *swapchain);
//     loadScene("config/scene.txt"); 
//     createPipelineLayout();
//     createPipeline();
// }

// VulkanApp::~VulkanApp() {
//     // vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
// }

// void VulkanApp::run() {
//     // mainLoop();
// }

// --- Recreate Swapchain and Dependent Resources on Window Resize ---
// void VulkanApp::recreateSwapchain() {
//     int width = 0, height = 0;
//     window.getFramebufferSize(width, height);

//     // Pause execution if minimized
//     while (width == 0 || height == 0) {
//         window.getFramebufferSize(width, height);
//         glfwWaitEvents();
//     }

//     vkDeviceWaitIdle(device.getDevice());

//     // Explicitly destroy old objects BEFORE creating new ones. 
//     pipeline.reset();
//     renderer.reset();
//     swapchain.reset();

//     // Create the new swapchain and renderer
//     swapchain = std::make_unique<VulkanSwapchain>(device, VkExtent2D{ static_cast<uint32_t>(width), static_cast<uint32_t>(height) });
//     renderer = std::make_unique<VulkanRenderer>(device, *swapchain);

//     // Recreate pipeline because it depends on the render pass!
//     createPipeline();
// }

// --- Pipeline Creation ---
// void VulkanApp::createPipelineLayout() {
//     VkPushConstantRange pushConstantRange{};
//     pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
//     pushConstantRange.offset = 0;
//     pushConstantRange.size = sizeof(SimplePushConstantData);

//     VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
//     pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
//     pipelineLayoutInfo.setLayoutCount = 0;
//     pipelineLayoutInfo.pSetLayouts = nullptr;
//     pipelineLayoutInfo.pushConstantRangeCount = 1;
//     pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

//     if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
//         throw std::runtime_error("failed to create pipeline layout!");
//     }
// }

// --- Pipeline Creation (Core Graphics State Setup) ---
// void VulkanApp::createPipeline() {
//     PipelineConfigInfo pipelineConfig{};
//     VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
//     pipelineConfig.renderPass = renderer->getRenderPass();
//     pipelineConfig.pipelineLayout = pipelineLayout;

//     pipeline = std::make_unique<VulkanPipeline>(
//         device,
//         "shaders/simple_shader.vert.spv",
//         "shaders/simple_shader.frag.spv",
//         pipelineConfig
//     );
// }

// --- Scene Loading and Main Loop ---
// void VulkanApp::loadScene(const std::string& filepath) {
//     std::ifstream file(filepath);
//     if (!file.is_open()) {
//         throw std::runtime_error("Failed to load config file: " + filepath);
//     }

//     std::string line;
//     while (std::getline(file, line)) {
//         if (line.empty() || line[0] == '#') continue;

//         std::stringstream ss(line);
//         std::string modelPath;
//         std::string texturePathOrFloat;

//         ss >> modelPath;

//         if (!(ss >> texturePathOrFloat)) continue;

//         std::string texturePath = "";
//         float px, py, pz, scale, rotY;

//         if (texturePathOrFloat.find(".png") != std::string::npos ||
//             texturePathOrFloat.find(".jpg") != std::string::npos) {
//             texturePath = texturePathOrFloat;
//             ss >> px >> py >> pz >> scale >> rotY;
//         }
//         else {
//             px = std::stof(texturePathOrFloat);
//             ss >> py >> pz >> scale >> rotY;
//         }
//         // --- TEMPORARILY COMMENTED OUT TO PASS COMPILER ---
//         /*
//         if (modelCache.find(modelPath) == modelCache.end()) {
//             std::vector<VulkanModel::Vertex> vertices;
//             if (!ObjLoader::loadModel(modelPath, vertices)) {
//                 std::cerr << "Warning: Could not load " << modelPath << "\n";
//                 continue;
//             }
//             modelCache[modelPath] = std::make_shared<VulkanModel>(device, vertices);
//         }
//         */

//         GameObject obj{};
//         obj.model = modelCache[modelPath];
//         obj.texturePath = texturePath;
//         obj.position = { px, py, pz };
//         obj.scale = { scale, scale, scale };
//         obj.rotation.y = rotY;

//         gameObjects.push_back(obj);
//     }
// }

// --- Main Loop and Resource Management (Core Rendering Logic) ---
// void VulkanApp::mainLoop() {
//     while (!window.shouldClose()) {
//         glfwPollEvents();
        
//         if (auto commandBuffer = renderer->beginFrame()) {
//                 renderer->beginSwapChainRenderPass(commandBuffer);
//                 renderGameObjects(commandBuffer);
//                 //pipeline->bind(commandBuffer);

//                 /*
//                 for (auto& obj : gameObjects) {
//                     SimplePushConstantData push{};
//                     //push.transform = camera.getProjection() * camera.getView() * obj.getTransformMatrix();

//                     vkCmdPushConstants(
//                         commandBuffer, pipelineLayout,
//                         VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
//                         0, sizeof(SimplePushConstantData), &push
//                     );

//                     obj.model->bind(commandBuffer);
//                     obj.model->draw(commandBuffer);
//                 }
//                 */

//                 renderer->endSwapChainRenderPass(commandBuffer);
//                 renderer->endFrame();
//             }
//     }
// }

// --- Entry Point ---
int main() {
    rtg::VulkanApp app;

    try {
        //VulkanApp app;
        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal Exception Detected:\n" << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}