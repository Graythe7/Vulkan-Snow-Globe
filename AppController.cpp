#include "AppController.hpp"
#include "VulkanApp.hpp"
#include "DayNightCycleSystem.hpp"

namespace rtg {

void AppController::processInput(VulkanApp& app, DayNightCycleSystem& dayNightSystem, GLFWwindow* window) {
    if (glfwGetKey(window, keys.exit) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    if (glfwGetKey(window, keys.reset) == GLFW_PRESS) {
        app.reset();
    }

    if (glfwGetKey(window, keys.increaseTime) == GLFW_PRESS) {
        dayNightSystem.increaseTimeSpeed();
    }
    if (glfwGetKey(window, keys.decreaseTime) == GLFW_PRESS) {
        dayNightSystem.decreaseTimeSpeed();
    }
}

} // namespace rtg