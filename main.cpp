#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanPipeline.hpp"
#include "VulkanModel.hpp"
#include "Camera.hpp"
#include "GameObject.hpp" 

#include <stdexcept>
#include <iostream>
#include <memory>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "ObjLoader.hpp"

// Add an identical struct in C++ so the CPU knows how large the data is
struct SimplePushConstantData {
    glm::mat4 modelMatrix{ 1.f };  // Holds object Position/Scale/Rotation (64 bytes)
    glm::mat4 viewProj{ 1.f };     // Holds Projection * View combined (64 bytes)
}; // Total size = 128 bytes (Well within Vulkan's minimum 128-byte guarantee)

class VulkanApp {
public:
    VulkanApp() {
        // Initialize pointers
        swapchain = std::make_unique<VulkanSwapchain>(device, VkExtent2D{800, 600});
        renderer = std::make_unique<VulkanRenderer>(device, *swapchain);
        loadScene("config/scene.txt"); // Parses the config file
        createPipelineLayout();
        createPipeline();
    }

    ~VulkanApp() {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }

    void run() {
        mainLoop();
    }

private:
    VulkanWindow window{800, 600, "Vulkan Framework - Engine Mode"};
    VulkanDevice device{window};
    
    // Now stored as pointers so we can safely destroy and recreate them on the fly!
    std::unique_ptr<VulkanSwapchain> swapchain;
    std::unique_ptr<VulkanRenderer> renderer;
    std::unique_ptr<VulkanPipeline> pipeline;
    std::unordered_map<std::string, std::shared_ptr<VulkanModel>> modelCache;
    std::vector<GameObject> gameObjects;
    VkPipelineLayout pipelineLayout; 
    
    void recreateSwapchain() {
        int width = 0, height = 0;
        window.getFramebufferSize(width, height);
        
        // Pause execution if minimized
        while (width == 0 || height == 0) {
            window.getFramebufferSize(width, height);
            glfwWaitEvents();
        }

        vkDeviceWaitIdle(device.getDevice());

        // Explicitly destroy old objects BEFORE creating new ones. 
        // This frees the sync objects and prevents the Vulkan surface from validating 
        // two concurrent unlinked swapchains which causes "failed to create swap chain!"
        pipeline.reset();
        renderer.reset();
        swapchain.reset();

        // Create the new swapchain and renderer
        swapchain = std::make_unique<VulkanSwapchain>(device, VkExtent2D{static_cast<uint32_t>(width), static_cast<uint32_t>(height)});
        renderer = std::make_unique<VulkanRenderer>(device, *swapchain);
        
        // Recreate pipeline because it depends on the render pass!
        createPipeline();
    }

    void createPipelineLayout() {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(SimplePushConstantData);

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = 0;
        pipelineLayoutInfo.pSetLayouts = nullptr;
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

        if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }
    }

    void createPipeline() {
        PipelineConfigInfo pipelineConfig{};
        VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
        pipelineConfig.renderPass = renderer->getRenderPass();
        pipelineConfig.pipelineLayout = pipelineLayout;

        pipeline = std::make_unique<VulkanPipeline>(
            device,
            "shaders/simple_shader.vert.spv",
            "shaders/simple_shader.frag.spv",
            pipelineConfig
        );
    }

    void loadScene(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            throw std::runtime_error("CRITICAL: Failed to load config file: " + filepath);
        }

        std::string line;
        while (std::getline(file, line)) {
            // Ignore comments and empty lines
            if (line.empty() || line[0] == '#') continue;

            std::stringstream ss(line);
            std::string modelPath;
            float px, py, pz, scale, rotY;

            // Extract data: Path X Y Z Scale RotY
            if (ss >> modelPath >> px >> py >> pz >> scale >> rotY) {

                // If model isn't loaded yet, load it into the cache
                if (modelCache.find(modelPath) == modelCache.end()) {
                    std::vector<VulkanModel::Vertex> vertices;
                    std::vector<uint32_t> indices; // <-- New layout marker vector for index allocation [cite: 120, 171]

                    // Now passing all 3 arguments to clear compiler error C2660 [cite: 148, 161, 172]
                    if (!ObjLoader::loadModel(modelPath, vertices, indices)) {
                        std::cerr << "Warning: Could not load " << modelPath << "\n";
                        continue;
                    }

                    // Temporary safety hand-off: still passing vertices to VulkanModel
                    // We will adjust this constructor to accept indices in Step 3
                    modelCache[modelPath] = std::make_shared<VulkanModel>(device, vertices, indices);
                }

                // Create the GameObject
                GameObject obj{};
                obj.model = modelCache[modelPath];
                obj.position = { px, py, pz };
                obj.scale = { scale, scale, scale };
                obj.rotation.y = rotY;

                gameObjects.push_back(obj);
            }
        }
    }

    void mainLoop() {
        Camera camera{};
        // Pass glm::vec3{0.0f, 0.0f, -1.0f} or glm::vec3{0.0f, 1.0f, 0.0f} to break the axis collision!
        camera.setViewTarget(glm::vec3(0.0f, -10.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f));;

        while (!window.shouldClose()) {
            glfwPollEvents();
            
            if (window.wasWindowResized()) {
                recreateSwapchain();
                window.resetWindowResizedFlag();
                continue;
            }

            // Keep Aspect ratio updated if the window resizes
            float aspect = swapchain->getSwapchainExtent().width / (float)swapchain->getSwapchainExtent().height;
            camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 1000.f); // Increased 'far' plane to 1000 to see the whole 200 unit desert

            try {
                if (auto commandBuffer = renderer->beginFrame()) {
                    renderer->beginSwapChainRenderPass(commandBuffer);
                    pipeline->bind(commandBuffer);
                    
                    // Loop through ALL game objects!
                    for (auto& obj : gameObjects) {
                        SimplePushConstantData push{};

                        // Assign the matrices to their dedicated, isolated slots!
                        push.modelMatrix = obj.getTransformMatrix();
                        push.viewProj = camera.getProjection() * camera.getView();

                        vkCmdPushConstants(
                            commandBuffer, pipelineLayout,
                            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                            0,
                            sizeof(SimplePushConstantData), // Automatically evaluates to 128 bytes now
                            &push
                        );
                        
                        obj.model->bind(commandBuffer);
                        obj.model->draw(commandBuffer);
                    }

                    renderer->endSwapChainRenderPass(commandBuffer);
                    renderer->endFrame();
                }
            } catch (const std::exception& e) {
                recreateSwapchain();
            }
        }
        vkDeviceWaitIdle(device.getDevice()); // Safe shutdown
    }
};

int main() {
    try {
        VulkanApp app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal Exception Detected:\n" << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}