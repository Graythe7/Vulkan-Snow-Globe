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
        -pipeline : VulkanPipeline
        +run() void
    }

    class VulkanWindow {
        -width : int
        -height : int
        -windowName : string
        -window : GLFWwindow*
        +VulkanWindow(width: int, height: int, name: string)
        +~VulkanWindow()
        +shouldClose() bool
        +createWindowSurface(instance: VkInstance, surface: VkSurfaceKHR*) void
        -initWindow() void
    }

    class VulkanDevice {
        +enableValidationLayers : bool
        -instance : VkInstance
        -device : VkDevice
        -surface : VkSurfaceKHR
        -window : VulkanWindow&
        +VulkanDevice(window: VulkanWindow&)
        +~VulkanDevice()
        +getDevice() VkDevice
        +getSurface() VkSurfaceKHR
        -createInstance() void
        -createSurface() void
    }

    class VulkanPipeline {
        +VulkanPipeline(vertFilepath: string, fragFilepath: string)
        -graphicsPipeline : VkPipeline
        -vertShaderModule : VkShaderModule
        -fragShaderModule : VkShaderModule
        +VulkanPipeline(device: VulkanDevice&, vert: string, frag: string, config: PipelineConfigInfo)
        +~VulkanPipeline()
        +static defaultPipelineConfigInfo(width: uint32_t, height: uint32_t) PipelineConfigInfo
        -readFile(filepath: string) std::vector~char~
        -createGraphicsPipeline(vertFilepath: string, fragFilepath: string) void
    }

    main ..> VulkanApp : instantiates & runs
    VulkanApp *-- VulkanWindow : contains (Composition)
    VulkanApp *-- VulkanDevice : contains (Composition)
    VulkanApp *-- VulkanPipeline : contains (Composition)
    
    VulkanDevice --> VulkanWindow : references (Dependency)
    VulkanPipeline --> VulkanDevice : references (Dependency)