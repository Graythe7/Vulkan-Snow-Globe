//#include "main.hpp"
#include "VulkanApp.hpp"

// std
#include <cstdlib>
#include <iostream>
#include <stdexcept>

// --- Entry Point ---
int main() {
    try {
        rtg::VulkanApp app;
        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal Exception Detected:\n" << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}