#pragma once 

#include "Camera.hpp"
#include "GameObject.hpp"

#include <vulkan/vulkan.h>

namespace rtg {
    struct FrameInfo {
        int frameIndex;
        float frameTime;
        VkCommandBuffer commandBuffer;
        Camera& camera;
        VkDescriptorSet globalDescriptorSet;
        GameObject::Map& gameObjects;

    private:
        // Declared but intentionally left unimplemented to prevent copying
        FrameInfo(const FrameInfo&);
        FrameInfo& operator=(const FrameInfo&);
    };
} // namespace rtg