#include "VulkanWindow.hpp"
#include "VulkanDevice.hpp"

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

    void mainLoop() {
        while (!window.shouldClose()) {
            glfwPollEvents();
            
            // Later, we will add: renderer.drawFrame();
        }
        
        // No manual cleanup needed!
        // The destructors of 'device' and 'window' handle it automatically (RAII).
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