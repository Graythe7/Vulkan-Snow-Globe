#pragma once 

#include "Camera.hpp"

#include <vulkan/vulkan.h>

namespace rtg {
    struct FrameInfo {
    int frameIndex;
    float frameTime;
    VkCommandBuffer commandBuffer;
    Camera &camera;
    VkDescriptorSet globalDescriptorSet;
    };
} // namespace rtg