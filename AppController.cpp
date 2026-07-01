#include "AppController.hpp"
#include "VulkanApp.hpp"

namespace rtg {

void AppController::processInput(VulkanApp& app, GLFWwindow* window) {
    if (glfwGetKey(window, keys.exit) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    if (glfwGetKey(window, keys.reset) == GLFW_PRESS) {
        app.reset();
    }
}

} // namespace rtg