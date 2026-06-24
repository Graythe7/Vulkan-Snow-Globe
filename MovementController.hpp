#pragma once 

#include "GameObject.hpp"
#include "VulkanWindow.hpp"

namespace rtg {
class MovementController final {
public:
    struct KeyMappings {
    int moveLeft = GLFW_KEY_A;
    int moveRight = GLFW_KEY_D;
    int moveForward = GLFW_KEY_W;
    int moveBackward = GLFW_KEY_S;
    int moveUp = GLFW_KEY_E;
    int moveDown = GLFW_KEY_Q;
    int lookLeft = GLFW_KEY_LEFT;
    int lookRight = GLFW_KEY_RIGHT;
    int lookUp = GLFW_KEY_UP;
    int lookDown = GLFW_KEY_DOWN;
    };

    void moveInPlaneXZ(GLFWwindow* window, float dt, GameObject& gameObject) const;

    // Getters and Setters for safe external access
    const KeyMappings& getKeys() const { return keys; }
    void setKeys(const KeyMappings& newKeys) { keys = newKeys; }

    float getMoveSpeed() const { return moveSpeed; }
    void setMoveSpeed(float speed) { moveSpeed = speed; }

    float getLookSpeed() const { return lookSpeed; }
    void setLookSpeed(float speed) { lookSpeed = speed; }

private:
    KeyMappings keys{};
    float moveSpeed{ 3.f };
    float lookSpeed{ 1.5f };
};
} // namespace rtg