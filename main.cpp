#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanPipeline.hpp"
#include "VulkanModel.hpp" 
#include "ObjLoader.hpp"
#include "Camera.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>
#include <iostream>
#include <memory>

// 2. Add an identical struct in C++ so the CPU knows how large the data is
struct SimplePushConstantData {
    glm::mat4 transform{1.f}; // Identity matrix
};

class VulkanApp {
public:
    VulkanApp() {
        // Initialize pointers
        swapchain = std::make_unique<VulkanSwapchain>(device, VkExtent2D{800, 600});
        renderer = std::make_unique<VulkanRenderer>(device, *swapchain);
        createPipelineLayout();
        createPipeline();
        loadModel(); //initialize model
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
    std::unique_ptr<VulkanModel> model; // Add this pointer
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

    void loadModel() {
        std::vector<VulkanModel::Vertex> groundVertices;
        
        bool success = ObjLoader::loadModel("models/ground.obj", groundVertices);
        if (!success) {
            throw std::runtime_error("CRITICAL: Failed to load models/ground.obj! Make sure the file exists relative to the executable.");
        }
        
        model = std::make_unique<VulkanModel>(device, groundVertices);
    }

    void mainLoop() {
        Camera camera{};
        // Pull the camera high up in the air (Y = -10.0f) and look down towards the center (Z = 0)
        // Remember in Vulkan, standard screenspace Y is down.
        camera.setViewTarget(glm::vec3(0.0f, -10.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));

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
                    
                    // 1. Give the Model a static Identity Matrix (don't spin the desert!)
                    glm::mat4 modelMatrix = glm::mat4(1.0f);

                    // 2. Combine into MVP Matrix
                    SimplePushConstantData push{};
                    push.transform = camera.getProjection() * camera.getView() * modelMatrix;
                    
                    vkCmdPushConstants(
                        commandBuffer, pipelineLayout,
                        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                        0, sizeof(SimplePushConstantData), &push 
                    );
                    
                    model->bind(commandBuffer);
                    model->draw(commandBuffer);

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