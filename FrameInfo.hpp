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

        // Prefixed parameters clear the naming conflict completely
        FrameInfo(int t_frameIndex,
            float t_frameTime,
            VkCommandBuffer t_commandBuffer,
            Camera& t_camera,
            VkDescriptorSet t_globalDescriptorSet,
            GameObject::Map& t_gameObjects)
            : frameIndex(t_frameIndex),
            frameTime(t_frameTime),
            commandBuffer(t_commandBuffer),
            camera(t_camera),
            globalDescriptorSet(t_globalDescriptorSet),
            gameObjects(t_gameObjects) {
            // No shadowing here anymore!
        }

        // Explicitly delete copy constructor and assignment operator to prevent copying
        FrameInfo(const FrameInfo&) = delete;
        FrameInfo& operator=(const FrameInfo&) = delete;
    };
} // namespace rtg