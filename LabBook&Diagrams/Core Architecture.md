<!-- This diagram captures the primary application flow, core engine services, and rendering orchestrators. -->
```mermaid
classDiagram
    class main {
        +main() int
    }

    class VulkanApp {
        -window : VulkanWindow
        -device : VulkanDevice
        -vulkanRenderer : VulkanRenderer
        -gameObjects : vector~GameObject~
        +run() void
        -loadGameObjects() void
    }

    class VulkanRenderer {
        -swapchain : unique_ptr~VulkanSwapchain~
        -commandBuffers : vector~VkCommandBuffer~
        +beginFrame() VkCommandBuffer
        +endFrame() void
        +beginSwapChainRenderPass(commandBuffer) void
        +endSwapChainRenderPass(commandBuffer) void
    }

    class RenderSystem {
        -pipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        +renderGameObjects(frameInfo, gameObjects) void
    }

    class PointLightSystem {
        -vulkanPipeline : unique_ptr~VulkanPipeline~
        +render(frameInfo) void
    }

    class VulkanWindow {
        -window : GLFWwindow*
        +shouldClose() bool
    }

    class VulkanDevice {
        -instance : VkInstance
        -device : VkDevice
        +getDevice() VkDevice
    }

    main ..> VulkanApp : Instantiates & Runs
    VulkanApp *-- VulkanWindow : Owns
    VulkanApp *-- VulkanDevice : Owns
    VulkanApp *-- VulkanRenderer : Owns
    VulkanApp *-- PointLightSystem : Owns
    
    RenderSystem ..> VulkanDevice : References
    VulkanRenderer *-- VulkanSwapchain : Manages
    VulkanRenderer --> VulkanDevice : References