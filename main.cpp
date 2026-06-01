#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanRenderer.hpp" // You need to implement this header/class

#include <iostream>
#include <stdexcept>

class VulkanApp {
public:
    void run() {
        mainLoop();
    }

private:
    // 1. Create the Window (High Cohesion: only handles windowing)
    VulkanWindow window{800, 600, "Hello Vulkan"};

    // 2. Create the Device (High Abstraction: hides all the instance/validation logic)
    VulkanDevice device{window};

    // 3. The Swapchain (connects to device and window size)
    // We initialize it using the window's current size
    VulkanSwapchain swapchain{
        device, 
        VkExtent2D{800, 600} 
    };

    // Add the renderer member, constructed with device and swapchain
    VulkanRenderer renderer{device, swapchain};

    void mainLoop() {
        while (!window.shouldClose()) {
            glfwPollEvents();
            
            // 1. Get command buffer & setup frame
            if (auto commandBuffer = renderer.beginFrame()) {
                
                // 2. Begin Pass
                renderer.beginSwapChainRenderPass(commandBuffer);
                
                // 3. Bind the pipeline and draw
                // pipeline.bind(commandBuffer);
                // vkCmdDraw(commandBuffer, 3, 1, 0, 0); // (Soon)
                
                // 4. End pass & frame
                renderer.endSwapChainRenderPass(commandBuffer);
                renderer.endFrame();
            }
        }
        
        // Wait for logical device to finish before cleaning up memory
        vkDeviceWaitIdle(device.getDevice()); 
    }
};

int main() {
    VulkanApp app;

    try {
        app.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}