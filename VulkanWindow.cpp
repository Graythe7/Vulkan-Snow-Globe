#include "VulkanWindow.hpp"

#include <stdexcept>

namespace rtg {

VulkanWindow::VulkanWindow(int width, int height, std::string name)
    : width(width), height(height), windowName(name) {
    initWindow();
}

VulkanWindow::~VulkanWindow() {
    //if (window) {
        glfwDestroyWindow(window);
    //}
    glfwTerminate();
}

void VulkanWindow::initWindow() {
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // Disable OpenGL context
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);   

    window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
    
    // if (!window) {
    //     throw std::runtime_error("Failed to create GLFW window");
    // }

    // glfwSetWindowUserPointer(window, this);
    // glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}

void VulkanWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) {
    if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create window surface!");
    }
}

// bool VulkanWindow::shouldClose() {
//     return glfwWindowShouldClose(window);
// }

// void VulkanWindow::createSurface(VkInstance instance, VkSurfaceKHR* surface) {
//     if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
//         throw std::runtime_error("Failed to create window surface!");
//     }
// }

// void VulkanWindow::getFramebufferSize(int& w, int& h) {
//     glfwGetFramebufferSize(window, &w, &h);
// }

// void VulkanWindow::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
//     auto vulkanWindow = reinterpret_cast<VulkanWindow*>(glfwGetWindowUserPointer(window));
//     vulkanWindow->framebufferResized = true;
//     vulkanWindow->width = width;
//     vulkanWindow->height = height;
// }
} // namespace rtg