#pragma once

//***********************************
// GameObject.hpp
// A struct to represent an object in the game world
// Contains a model and its transform (position, rotation, scale), and texture path data
//***********************************

#include "VulkanModel.hpp"

#include <memory>
// #include <string>
// #include <glm/gtc/matrix_transform.hpp>

namespace rtg {

struct Transform2dComponent {
  glm::vec2 translation{};  // (position offset)
  glm::vec2 scale{1.f, 1.f};
  float rotation;

  glm::mat2 mat2() {
    const float s = glm::sin(rotation);
    const float c = glm::cos(rotation);
    glm::mat2 rotMatrix{{c, s}, {-s, c}};

    glm::mat2 scaleMat{{scale.x, .0f}, {.0f, scale.y}};
    return rotMatrix * scaleMat;
  }

    // std::shared_ptr<VulkanModel> model{};
    // std::string texturePath = ""; // Stores the model's texture file path string
    // glm::vec3 position{0.0f};
    // glm::vec3 rotation{0.0f}; // euler angles
    // glm::vec3 scale{1.0f};

    // glm::mat4 getTransformMatrix() const {
    //     // Translation * Rotation * Scale
    //     glm::mat4 transform = glm::translate(glm::mat4(1.0f), position);

    //     // Simple Y-axis rotation first (most common for plants/ground)
    //     transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    //     transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    //     transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    //     transform = glm::scale(transform, scale);

    //     return transform;
    // }
};

class GameObject {
public:
    using id_t = unsigned int;

    static GameObject createGameObject() {
        static id_t currentId = 0;
        return GameObject{currentId++};
    }

    GameObject(const GameObject &) = delete;
    GameObject &operator=(const GameObject &) = delete;
    GameObject(GameObject &&) = default;
    GameObject &operator=(GameObject &&) = default;

    id_t getId() { return id; }

    std::shared_ptr<VulkanModel> model{};
    glm::vec3 color{};
    Transform2dComponent transform2d{};
private:

  GameObject(id_t objId) : id{objId} {}
  id_t id;

};
} // namespace rtg