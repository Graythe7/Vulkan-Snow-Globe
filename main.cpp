#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp"
#include "VulkanPipeline.hpp"

#include <stdexcept>
#include <iostream>
#include <memory>

class VulkanApp {
public:
    VulkanApp() {
        createPipelineLayout();
        createPipeline();
    }

    void run() {
        mainLoop();
    }

    ~VulkanApp() {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }

private:
    VulkanWindow window{800, 600, "Vulkan Framework - Triangle"};
    VulkanDevice device{window};
    VulkanSwapchain swapchain{device, VkExtent2D{800, 600}};
    VulkanRenderer renderer{device, swapchain};

    // We use a unique_ptr so we can initialize it in a dedicated method 
    // where its setup code won't clutter the class field initializers
    std::unique_ptr<VulkanPipeline> pipeline;
    VkPipelineLayout pipelineLayout; 
    
    void createPipelineLayout() {
        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = 0; // Will be handy when moving to PushConstants / DescriptorSets
        pipelineLayoutInfo.pSetLayouts = nullptr;
        pipelineLayoutInfo.pushConstantRangeCount = 0;
        pipelineLayoutInfo.pPushConstantRanges = nullptr;

        if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }
    }

    void createPipeline() {
        PipelineConfigInfo pipelineConfig{};
        VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
        
        // Link our pipeline directly to the Swapchain's render pass format parameters
        pipelineConfig.renderPass = renderer.getRenderPass();
        pipelineConfig.pipelineLayout = pipelineLayout;

        // Path should match your CMake binary execution directory, or standard app working directory
        pipeline = std::make_unique<VulkanPipeline>(
            device,
            "shaders/simple_shader.vert.spv",
            "shaders/simple_shader.frag.spv",
            pipelineConfig
        );
    }

    void mainLoop() {
        while (!window.shouldClose()) {
            glfwPollEvents();
            
            // Get the command buffer and sync frame primitives
            if (auto commandBuffer = renderer.beginFrame()) {
                
                // Begin Pass
                renderer.beginSwapChainRenderPass(commandBuffer);
                
                // Bind our specific pipeline and Draw!
                pipeline->bind(commandBuffer);
                
                // Draw 3 vertices, 1 instance, start at vertex 0, instance 0 
                vkCmdDraw(commandBuffer, 3, 1, 0, 0); 
                
                // End Pass & submit frame
                renderer.endSwapChainRenderPass(commandBuffer);
                renderer.endFrame();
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