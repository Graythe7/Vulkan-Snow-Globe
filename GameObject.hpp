#pragma once

//***********************************
// GameObject.hpp
// A struct to represent an object in the game world
// Contains a model and its transform (position, rotation, scale), and texture path data
//***********************************

#include "VulkanModel.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <vulkan/vulkan.h>
#include <memory>
#include <unordered_map>

namespace rtg {

struct TransformComponent {
    glm::vec3 translation{};
    glm::vec3 scale{1.f, 1.f, 1.f};
    glm::vec3 rotation{};
    glm::mat4 mat4() const;
    glm::mat3 normalMatrix() const;
};

class GameObject final  {
public:
    using id_t = unsigned int;
    using Map = std::unordered_map<id_t, GameObject>;

    static GameObject createGameObject() {
        static id_t currentId = 0;
        GameObject obj{ currentId++ };
        return std::move(obj);
    }

    GameObject(const GameObject &) = delete;
    GameObject &operator=(const GameObject &) = delete;
    GameObject(GameObject &&) = default;
    GameObject &operator=(GameObject &&) = default;

    id_t getId() const { return id; }

    // Model Accessors
    std::shared_ptr<VulkanModel> getModel() const { return model; }
    void setModel(std::shared_ptr<VulkanModel> newModel) { model = newModel; }

    // Texture Descriptor Set Accessors
    VkDescriptorSet getTextureDescriptorSet() const { return textureDescriptorSet; }
    void setTextureDescriptorSet(VkDescriptorSet descriptorSet) { textureDescriptorSet = descriptorSet; }

    // Color Accessors
    const glm::vec3& getColor() const { return color; }
    void setColor(const glm::vec3& newColor) { color = newColor; }

    // Transform Accessors
    const TransformComponent& getTransform() const { return transform; }
    void setTransform(const TransformComponent& newTransform) { transform = newTransform; }
    TransformComponent& getTransform() { return transform; }
private:

    explicit GameObject(id_t objId) : id{objId} {}
    id_t id;

    std::shared_ptr<VulkanModel> model{};
    glm::vec3 color{};
    TransformComponent transform{};
    VkDescriptorSet textureDescriptorSet{VK_NULL_HANDLE};
};
} // namespace rtg