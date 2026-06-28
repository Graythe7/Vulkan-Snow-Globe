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

        // Add this constructor to allow initialization
        FrameInfo(int frameIndex,
            float frameTime,
            VkCommandBuffer commandBuffer,
            Camera& camera,
            VkDescriptorSet globalDescriptorSet,
            GameObject::Map& gameObjects)
            : frameIndex(frameIndex),
            frameTime(frameTime),
            commandBuffer(commandBuffer),
            camera(camera),
            globalDescriptorSet(globalDescriptorSet),
            gameObjects(gameObjects) {
        }

        // Explicitly delete copy constructor and assignment operator to prevent copying
        FrameInfo(const FrameInfo&) = delete;
        FrameInfo& operator=(const FrameInfo&) = delete;
    };
} // namespace rtg