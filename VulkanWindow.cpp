#include "VulkanWindow.hpp"

#include <stdexcept>

namespace rtg {

    VulkanWindow::VulkanWindow(int width, int height, const std::string& name)
        : m_width(width), m_height(height), m_windowName(name) {
        initWindow();
    }

    VulkanWindow::~VulkanWindow() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void VulkanWindow::initWindow() {
        glfwInit();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

        m_window = glfwCreateWindow(m_width, m_height, m_windowName.c_str(), nullptr, nullptr);

        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window, framebufferResizeCallback);
    }

    void VulkanWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) const {
        if (glfwCreateWindowSurface(instance, m_window, nullptr, surface) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create window surface!");
        }
    }

    void VulkanWindow::framebufferResizeCallback(GLFWwindow* handle, int width, int height) {
        auto windowPtr = reinterpret_cast<VulkanWindow*>(glfwGetWindowUserPointer(handle));
        windowPtr->m_framebufferResized = true;
        windowPtr->m_width = width;
        windowPtr->m_height = height;
    }
} // namespace rtg