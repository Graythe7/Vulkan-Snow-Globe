<!-- This diagram isolates data structures, uniform buffer management, and asset loading utilities. -->
```mermaid
classDiagram
    class GameObject {
        +model : shared_ptr~VulkanModel~
        +transform : TransformComponent
        +color : glm::vec3
    }

    class VulkanModel {
        -vertexBuffer : unique_ptr~Buffer~
        -indexBuffer : unique_ptr~Buffer~
        +bind(commandBuffer) void
        +draw(commandBuffer) void
    }

    class Buffer {
        -buffer : VkBuffer
        -memory : VkDeviceMemory
        +map() VkResult
        +unmap() void
    }

    class Camera {
        -projectionMatrix : glm::mat4
        +setPerspectiveProjection() void
        +getProjection() const
    }

    class MovementController {
        +moveInPlaneXZ(window, dt, gameObject) void
    }

    class ObjLoader {
        +static loadModel(filepath, outData, outError) bool
    }

    GameObject *-- TransformComponent : Contains
    GameObject --> VulkanModel : References
    VulkanModel *-- Buffer : Contains Vertex/Index Buffers
    VulkanModel ..> ObjLoader : Uses for Assets