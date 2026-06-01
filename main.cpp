#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanPipeline.hpp"
#include "VulkanModel.hpp" // Add this include

#include <stdexcept>
#include <iostream>
#include <memory>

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
        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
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
        std::vector<VulkanModel::Vertex> vertices{
            {{0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
            {{0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
            {{-0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}}
        };
        model = std::make_unique<VulkanModel>(device, vertices);
    }

    void mainLoop() {
        while (!window.shouldClose()) {
            glfwPollEvents();

            if (window.wasWindowResized()) {
                recreateSwapchain();
                window.resetWindowResizedFlag();
                continue;
            }
            
            try {
                if (auto commandBuffer = renderer->beginFrame()) {
                    renderer->beginSwapChainRenderPass(commandBuffer);
                    
                    pipeline->bind(commandBuffer);
                    model->bind(commandBuffer);
                    model->draw(commandBuffer);
                    
                    renderer->endSwapChainRenderPass(commandBuffer);
                    renderer->endFrame();
                }
            } catch (const std::exception& e) {
                // If Vulkan throws an exception during draw (like VK_ERROR_OUT_OF_DATE_KHR), catch it
                // We will gracefully recreate the swapchain on the next loop iteration
                recreateSwapchain();
            }
        }
        vkDeviceWaitIdle(device.getDevice());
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