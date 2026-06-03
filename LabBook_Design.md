```mermaid
classDiagram
    direction TB

    class VulkanApp {
        -VulkanWindow window
        -VulkanDevice device
        -unique_ptr~VulkanSwapchain~ swapchain
        -unique_ptr~VulkanRenderer~ renderer
        -unique_ptr~VulkanPipeline~ pipeline
        +VulkanApp()
        +run()
        -createPipelineLayout() void
        -createPipeline() void
    }

    class VulkanWindow {
        -GLFWwindow* window
        -int width
        -int height
        +wasWindowResized() bool
        +getGLFWWindow() GLFWwindow*
    }

    class VulkanDevice {
        -VkInstance instance
        -VkDevice device
        -VkPhysicalDevice physicalDevice
        +getDevice() VkDevice
    }

    class VulkanSwapchain {
        -VkSwapchainKHR swapChain
        -VkExtent2D windowExtent
        +getSwapchainExtent() VkExtent2D
    }

    class VulkanRenderer {
        -VkRenderPass renderPass
        -vector~VkCommandBuffer~ commandBuffers
        +beginFrame() VkCommandBuffer
    }

    class VulkanPipeline {
        -VkPipeline graphicsPipeline
        +bind(VkCommandBuffer) void
    }

    %% Core Framework Architecture Connections
    VulkanApp *-- VulkanWindow : Composition (Owns)
    VulkanApp *-- VulkanDevice : Composition (Owns)
    VulkanApp *-- VulkanSwapchain : Composition (Owns)
    VulkanApp *-- VulkanRenderer : Composition (Owns)
    VulkanApp *-- VulkanPipeline : Composition (Owns)

    VulkanDevice --> VulkanWindow : Association (References)
    VulkanSwapchain --> VulkanDevice : Association (References)
    VulkanRenderer --> VulkanDevice : Association (References)
    VulkanRenderer --> VulkanSwapchain : Association (References)
    VulkanPipeline --> VulkanDevice : Association (References)