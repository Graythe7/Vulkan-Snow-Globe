#pragma once

#include "VulkanWindow.hpp"

namespace rtg {

class VulkanApp;

class AppController {
public:
    struct KeyMappings {
        int exit = GLFW_KEY_ESCAPE;
        int reset = GLFW_KEY_R;
    };

    void processInput(VulkanApp& app, GLFWwindow* window);

private:
    KeyMappings keys{};
};

} // namespace rtg