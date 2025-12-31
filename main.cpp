// 1. Define GLFW_INCLUDE_VULKAN so GLFW includes the Vulkan headers
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

// 2. Include GLM
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

#include <iostream>
#include <vector>

int main() {
    // --- Initialize GLFW ---
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Tell GLFW NOT to create an OpenGL context (we are using Vulkan)
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    // Disable window resizing for this basic test
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    // Create the Window (800x600)
    GLFWwindow* window = glfwCreateWindow(800, 600, "Hello Vulkan from visual studio", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // --- Test GLM (Just to prove it linked correctly) ---
    glm::mat4 testMatrix(1.0f);
    glm::vec4 testVector(1.0f, 0.0f, 0.0f, 1.0f);
    auto result = testMatrix * testVector;
    // (We won't print this, just compiling it proves GLM works)

    // --- Vulkan Initialization ---
    // 1. Get Extensions required by GLFW
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    
    std::vector<const char*> requiredExtensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

    // 2. Add macOS Portability Extension if needed
    #ifdef __APPLE__
    requiredExtensions.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
    #endif

    // 3. Create Instance Info
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Hello Triangle";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = (uint32_t)requiredExtensions.size();
    createInfo.ppEnabledExtensionNames = requiredExtensions.data();

    #ifdef __APPLE__
    createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    #endif

    VkInstance instance;
    if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
        std::cerr << "failed to create instance!" << std::endl;
        return -1;
    }
    
    std::cout << "SUCCESS: Vulkan Instance Created & Window Opened!" << std::endl;

    // --- Main Loop ---
    // Keep the window open until the user closes it
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }

    // --- Cleanup ---
    vkDestroyInstance(instance, nullptr);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}