#pragma once 

#include "Camera.hpp"
#include "GameObject.hpp"

#include <vulkan/vulkan.h>

namespace rtg {
    struct FrameInfo {
    int frameIndex;
    float frameTime;
    VkCommandBuffer commandBuffer;
    Camera &camera;
    VkDescriptorSet globalDescriptorSet;
    GameObject::Map &gameObjects;

    // Add this constructor to allow initialization
    FrameInfo(int frameIndex, 
                float frameTime, 
                VkCommandBuffer commandBuffer, 
                Camera &camera, 
                VkDescriptorSet globalDescriptorSet, 
                GameObject::Map &gameObjects)
        : frameIndex(frameIndex), 
            frameTime(frameTime), 
            commandBuffer(commandBuffer), 
            camera(camera), 
            globalDescriptorSet(globalDescriptorSet), 
            gameObjects(gameObjects) {}

    private:
    // Declared but intentionally left unimplemented to prevent copying
    FrameInfo(const FrameInfo&);
    FrameInfo& operator=(const FrameInfo&);
    };
} // namespace rtg