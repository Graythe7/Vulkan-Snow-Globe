cmake_minimum_required(VERSION 3.14) # FetchContent requires 3.14+

project(VulkanPortable VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 1. Dependencies via FetchContent ---
include(FetchContent)

# A. Download and Setup GLFW
message(STATUS "Fetching GLFW...")
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.3.8 # Use a stable version tag
)
# Disable extra GLFW stuff we don't need to speed up build
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# B. Download and Setup GLM
message(STATUS "Fetching GLM...")
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        0.9.9.8
)
FetchContent_MakeAvailable(glm)

# --- 2. Find System Vulkan ---
find_package(Vulkan REQUIRED)

# --- 3. Define the Executable ---
add_executable(
    VulkanApp main.cpp 
    "VulkanWindow.hpp" 
    "VulkanWindow.cpp" 
    "VulkanDevice.hpp" 
    "VulkanDevice.cpp"
    "VulkanSwapchain.hpp"
    "VulkanSwapchain.cpp"
    "VulkanRenderer.hpp"
    "VulkanRenderer.cpp"
    "VulkanPipeline.hpp" 
    "VulkanPipeline.cpp")

# --- 4. Link Libraries ---
# Link Vulkan, GLFW, and GLM
target_link_libraries(VulkanApp 
    PRIVATE 
    Vulkan::Vulkan
    glfw    # The target created by FetchContent
    glm     # The target created by FetchContent
)

# --- 5. macOS Specifics ---
if(APPLE)
    set_target_properties(VulkanApp PROPERTIES 
        BUILD_RPATH "$ENV{VULKAN_SDK}/lib"
        INSTALL_RPATH "$ENV{VULKAN_SDK}/lib"
    )
    # Note: FetchContent/GLFW handles the Cocoa frameworks automatically!
endif()

# to write down exactly where every header file is located
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)