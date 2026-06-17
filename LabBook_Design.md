```mermaid

classDiagram
    class main {
        +main() int
    }

   class VulkanApp {
        +static constexpr int WIDTH = 800
        +static constexpr int HEIGHT = 600
        -window : VulkanWindow
        -device : VulkanDevice
        -vulkanSwapChain : VulkanSwapchain
        -vulkanPipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        -commandBuffers : vector~VkCommandBuffer~
        -gameObjects : vector~GameObject~
        +VulkanApp()
        +~VulkanApp()
        +run() void
        -loadGameObjects() void
        -createPipelineLayout() void
        -createPipeline() void
        -createCommandBuffers() void
        -drawFrame() void
        -recreateSwapChain() void
        -recordCommandBuffer(imageIndex: int) void
        -renderGameObjects(commandBuffer: VkCommandBuffer) void
    }

  class VulkanWindow {
        -width : int
        -height : int
        -window : GLFWwindow*
        +shouldClose() bool
    }

    class VulkanDevice {
        +enableValidationLayers : bool
        -instance : VkInstance
        -device : VkDevice
        -surface : VkSurfaceKHR
        -window : VulkanWindow&
        +VulkanDevice(window: VulkanWindow&)
        +getDevice() VkDevice
        +getSurface() VkSurfaceKHR
        -createInstance() void
        -createSurface() void
    }

    class VulkanSwapchain {
        +static constexpr int MAX_FRAMES_IN_FLIGHT = 2
        -device : VulkanDevice&
        -swapChain : VkSwapchainKHR
        -renderPass : VkRenderPass
        -swapChainFramebuffers : vector~VkFramebuffer~
        -swapChainImages : vector~VkImage~
        -swapChainImageViews : vector~VkImageView~
        +VulkanSwapchain(deviceRef: VulkanDevice&, windowExtent: VkExtent2D)
        +getFrameBuffer(index: int) VkFramebuffer
        +getRenderPass() VkRenderPass
        +acquireNextImage(imageIndex: uint32_t*) VkResult
        +submitCommandBuffers(buffers: const VkCommandBuffer*, imageIndex: uint32_t*) VkResult
    }

    class VulkanPipeline {
        -device : VulkanDevice&
        +VulkanPipeline(vertFilepath: string, fragFilepath: string)
        -graphicsPipeline : VkPipeline
        -vertShaderModule : VkShaderModule
        -fragShaderModule : VkShaderModule
        +VulkanPipeline(device: VulkanDevice&, vert: string, frag: string, config: PipelineConfigInfo)
        +~VulkanPipeline()
        +static defaultPipelineConfigInfo(width: uint32_t, height: uint32_t) PipelineConfigInfo
        -readFile(filepath: string) std::vector~char~
        -createGraphicsPipeline(vertFilepath: string, fragFilepath: string) void
        +bind(commandBuffer: VkCommandBuffer) void
    }

    class VulkanModel {
        -device : VulkanDevice&
        -vertexBuffer : VkBuffer
        -vertexBufferMemory : VkDeviceMemory
        -vertexCount : uint32_t
        +VulkanModel(device: VulkanDevice&, vertices: const vector~Vertex~&)
        +bind(commandBuffer: VkCommandBuffer) void
        +draw(commandBuffer: VkCommandBuffer) void
    }

    class GameObject {
        +model : shared_ptr~VulkanModel~
        +color : glm::vec3
        +transform2d : Transform2dComponent
        -id : id_t
        +static createGameObject() GameObject
        +getId() id_t
        }

    class Transform2dComponent {
        +translation : glm::vec2
        +scale : glm::vec2
        +rotation : float
        +mat2() glm::mat2
        }

    main ..> VulkanApp : instantiates & runs
    VulkanApp *-- VulkanWindow : contains (Composition)
    VulkanApp *-- VulkanDevice : contains (Composition)
    VulkanApp *-- VulkanSwapchain : contains (Composition)
    VulkanApp *-- VulkanPipeline : contains (Composition)
    VulkanApp *-- GameObject : aggregates (vector)

    GameObject *-- Transform2dComponent : contains
    GameObject --> VulkanModel : shares asset ownership (shared_ptr)

    VulkanDevice --> VulkanWindow : references (Dependency)
    VulkanSwapchain --> VulkanDevice : references (Dependency)
    VulkanPipeline --> VulkanDevice : references (Dependency)
    VulkanModel --> VulkanDevice : references (Dependency)