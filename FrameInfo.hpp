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
    FrameInfo(int p_frameIndex,
        float p_frameTime,
        VkCommandBuffer p_commandBuffer,
        Camera& p_camera,
        VkDescriptorSet p_globalDescriptorSet,
        GameObject::Map& p_gameObjects)
        : frameIndex(p_frameIndex),
        frameTime(p_frameTime),
        commandBuffer(p_commandBuffer),
        camera(p_camera),
        globalDescriptorSet(p_globalDescriptorSet),
        gameObjects(p_gameObjects) {
    }

    private:
    // Declared but intentionally left unimplemented to prevent copying
    FrameInfo(const FrameInfo&);
    FrameInfo& operator=(const FrameInfo&);
    };
} // namespace rtg