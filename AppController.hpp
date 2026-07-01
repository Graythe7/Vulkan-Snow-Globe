#pragma once

#include "VulkanWindow.hpp"

namespace rtg {

class VulkanApp;
class DayNightCycleSystem;

class AppController {
public:
    struct KeyMappings {
        int exit = GLFW_KEY_ESCAPE;
        int reset = GLFW_KEY_R;
        int increaseTime = GLFW_KEY_T;
        int decreaseTime = GLFW_KEY_G; // Using G to avoid conflict with Shift+t
    };

    void processInput(VulkanApp& app, DayNightCycleSystem& dayNightSystem, GLFWwindow* window);

private:
    KeyMappings keys{};
};

} // namespace rtg