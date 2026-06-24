#include "VulkanWindow.hpp"

#include <stdexcept>

namespace rtg {

VulkanWindow::VulkanWindow(int width, int height, std::string name)
    : m_width(width), m_height(height), windowName(name) {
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

    window = glfwCreateWindow(m_width, m_height, windowName.c_str(), nullptr, nullptr);

    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}

void VulkanWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) {
    if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create window surface!");
    }
}
void VulkanWindow::framebufferResizeCallback(GLFWwindow *_window, int width, int height) {
  auto windowPtr = reinterpret_cast<VulkanWindow*>(glfwGetWindowUserPointer(_window));
  windowPtr->framebufferResized = true;
  windowPtr->m_width = width;
  windowPtr->m_height = height;
}
} // namespace rtg