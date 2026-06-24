#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

//#include <stdexcept>
#include <string>
//#include <vector>

namespace rtg {
class VulkanWindow final {
public:
  
    VulkanWindow(int width, int height, const std::string& name);
    ~VulkanWindow();

    VulkanWindow(const VulkanWindow&) = delete;
    VulkanWindow& operator=(const VulkanWindow&) = delete;

    // Checks if the window is still open
    bool shouldClose() const { return glfwWindowShouldClose(m_window); }
    VkExtent2D getExtent() const { return { static_cast<uint32_t>(m_width), static_cast<uint32_t>(m_height) }; }
    bool wasWindowResized() const { return m_framebufferResized; }
    void resetWindowResizedFlag() { m_framebufferResized = false; } // Kept non-const since it modifies state
    GLFWwindow* getGLFWwindow() const { return m_window; }

    void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) const;


private:
    static void framebufferResizeCallback(GLFWwindow* handle, int width, int height);
    void initWindow();

    int m_width;
    int m_height;
    GLFWwindow* m_window;
    std::string m_windowName;
    bool m_framebufferResized = false;
};
} // namespace rtg