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
    URL      https://github.com/glfw/glfw/releases/download/3.3.8/glfw-3.3.8.zip
    #GIT_REPOSITORY https://github.com/glfw/glfw.git
    #GIT_TAG        3.3.8 # Use a stable version tag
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
    URL      https://github.com/g-truc/glm/releases/download/0.9.9.8/glm-0.9.9.8.zip
    #GIT_REPOSITORY https://github.com/g-truc/glm.git
    #GIT_TAG        0.9.9.8
)
FetchContent_MakeAvailable(glm)

# --- 2. Find System Vulkan ---
find_package(Vulkan REQUIRED)

# --- 3. Define the Executable ---
add_executable(
    VulkanApp 
    main.cpp 
    "VulkanApp.hpp"
    "VulkanApp.cpp"
    "VulkanWindow.hpp" 
    "VulkanWindow.cpp" 
    "VulkanDevice.hpp" 
    "VulkanDevice.cpp"
    "VulkanSwapchain.hpp"
    "VulkanSwapchain.cpp"
    "VulkanRenderer.hpp"
    "VulkanRenderer.cpp"
    "RenderSystem.hpp"
    "RenderSystem.cpp"
    "VulkanPipeline.hpp" 
    "VulkanPipeline.cpp"    
    "VulkanModel.hpp"
    "VulkanModel.cpp"
    "ObjLoader.hpp"
    "ObjLoader.cpp"
    "Camera.hpp"
    "Camera.cpp"
    "MovementController.hpp"
    "MovementController.cpp"
    "AppController.hpp"
    "AppController.cpp"
    "GameObject.hpp"
    "GameObject.cpp"
    "Buffer.hpp"
    "Buffer.cpp"
    "FrameInfo.hpp"
    "Descriptors.hpp"
    "Descriptors.cpp"
    "GlobeSystem.hpp"
    "GlobeSystem.cpp"
    "GroundSystem.hpp"
    "GroundSystem.cpp"
    "VulkanTexture.hpp"
    "VulkanTexture.cpp"
    "DayNightCycleSystem.hpp"
    "DayNightCycleSystem.cpp"
    "ParticleSystem.hpp"
    "ParticleSystem.cpp"
    "GlobalUbo.hpp"
    )

# --- Automate Runtime Asset Synchronization (POST-BUILD) ---
# This ensures that the 'config' directory is always copied to the build output directory after building the executable.
add_custom_command(TARGET VulkanApp POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/config/objects.cfg"
        "$<TARGET_FILE_DIR:VulkanApp>/config/objects.cfg"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/models"
        "$<TARGET_FILE_DIR:VulkanApp>/models"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/textures"
        "$<TARGET_FILE_DIR:VulkanApp>/textures"
    COMMENT "Syncing runtime assets (config & models & textures) to build output directory..."

)

# --- 4. Link Libraries ---
# Link Vulkan, GLFW, and GLM
target_link_libraries(VulkanApp 
    PRIVATE 
    Vulkan::Vulkan
    glfw    # The target created by FetchContent
    glm     # The target created by FetchContent
)

# This points CMake to the 'external' folder
target_include_directories(VulkanApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/externals)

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

# --- 6. Compile Shaders ---
find_program(GLSLC glslc PATHS ENV VULKAN_SDK)
if(NOT GLSLC)
    message(FATAL_ERROR "glslc not found! Ensure Vulkan SDK is installed and VULKAN_SDK environment variable is set.")
endif()

set(SHADER_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/simple_shader.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/simple_shader.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/ground.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/ground.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/point_light.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/point_light.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/skybox.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/skybox.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/translucent_globe.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/translucent_globe.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/particle.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/particle.frag"
)

# Output directory for compiled SPV shaders
set(SPV_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders")
file(MAKE_DIRECTORY ${SPV_DIR})

foreach(SHADER_FILE ${SHADER_FILES})
    get_filename_component(FILE_NAME ${SHADER_FILE} NAME)
    set(SPV_FILE "${SPV_DIR}/${FILE_NAME}.spv")

    add_custom_command(
        OUTPUT ${SPV_FILE}
        COMMAND ${GLSLC} ${SHADER_FILE} -o ${SPV_FILE}
        DEPENDS ${SHADER_FILE}
        COMMENT "Compiling shader ${FILE_NAME} to SPIR-V..."
    )
    list(APPEND SPV_FILES ${SPV_FILE})
endforeach()

# Add a target to ensure shaders are built before the application!
add_custom_target(Shaders DEPENDS ${SPV_FILES})
add_dependencies(VulkanApp Shaders)
