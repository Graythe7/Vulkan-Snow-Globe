#include "VulkanApp.hpp"

namespace rtg{

void VulkanApp::run() {
    while (!window.shouldClose()) {
        glfwPollEvents();
    }
}

}