#pragma once

//***********************************
// GameObject.hpp
// A simple struct to represent an object in the game world
// Contains a model and its transform (position, rotation, scale), and texture path data
//***********************************

#include "VulkanModel.hpp"
#include <memory>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

struct GameObject {
    std::shared_ptr<VulkanModel> model{};
    std::string texturePath = ""; // Stores the model's texture file path string
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f}; // euler angles
    glm::vec3 scale{1.0f};

    glm::mat4 getTransformMatrix() const {
        // Translation * Rotation * Scale
        glm::mat4 transform = glm::translate(glm::mat4(1.0f), position);

        // Simple Y-axis rotation first (most common for plants/ground)
        transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

        transform = glm::scale(transform, scale);

        return transform;
    }
};