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

    // Trigger fire effect on object with ID 2 (Sakura flower)
    if (glfwGetKey(window, keys.fireEffect) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_F4) == GLFW_PRESS) {
        if (!fireEffectKeyPressed) {
            app.triggerFireOnObject(2);
            fireEffectKeyPressed = true;
        }
    } else {
        fireEffectKeyPressed = false;
    }
}

} // namespace rtg