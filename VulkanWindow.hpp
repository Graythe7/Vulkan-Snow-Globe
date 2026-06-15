#pragma once

//***********************************
// VulkanWindow.hpp
// A class to encapsulate a GLFW window with Vulkan support
//***********************************

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

//#include <stdexcept>
#include <string>
//#include <vector>

namespace rtg {
class VulkanWindow {
public:
  
    VulkanWindow(int width, int height, std::string name);
    ~VulkanWindow();

    VulkanWindow(const VulkanWindow&) = delete;
    VulkanWindow& operator=(const VulkanWindow&) = delete;

    // Checks if the window is still open
    bool shouldClose() { return glfwWindowShouldClose(window); }
    VkExtent2D getExtent() { return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)}; }

    // Helper to create the Vulkan Surface (Decouples Window logic from Renderer)
    // void createSurface(VkInstance instance, VkSurfaceKHR* surface);

    // Get the required extensions for this specific OS
    // void getFramebufferSize(int& width, int& height);

    // Accessor for the raw window handle (only if strictly needed)
    // GLFWwindow* getGLFWWindow() const { return window; }
    // bool wasWindowResized() { return framebufferResized; }
    // void resetWindowResizedFlag() { framebufferResized = false; }

    void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface);


private:
    void initWindow();
    //static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    int width;
    int height;

    GLFWwindow* window;
    std::string windowName;

    //bool framebufferResized = false;
};
} // namespace rtg