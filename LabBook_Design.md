```mermaid

classDiagram
    class main {
        +main() int
    }

    class VulkanApp {
        +static constexpr int WIDTH = 800
        +static constexpr int HEIGHT = 600
        -window : VulkanWindow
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
        -initWindow() void
    }

    class VulkanPipeline {
        +VulkanPipeline(vertFilepath: string, fragFilepath: string)
        -readFile(filepath: string) std::vector~char~
        -createGraphicsPipeline(vertFilepath: string, fragFilepath: string) void
    }

    main ..> VulkanApp : instantiates & runs
    VulkanApp *-- VulkanWindow : contains (Composition)
    VulkanApp *-- VulkanPipeline : contains (Composition)