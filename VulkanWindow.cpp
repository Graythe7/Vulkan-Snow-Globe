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

    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}

void VulkanWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) {
    if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create window surface!");
    }
}
void VulkanWindow::framebufferResizeCallback(GLFWwindow *window, int width, int height) {
  auto windowPtr = reinterpret_cast<VulkanWindow*>(glfwGetWindowUserPointer(window));
  windowPtr->framebufferResized = true;
  windowPtr->width = width;
  windowPtr->height = height;
}
} // namespace rtg