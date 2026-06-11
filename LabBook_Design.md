```mermaid

classDiagram
    direction TB

    %% 1. Core Engine App
    class VulkanApp {
        +run() void
    }

    %% 2. Window & Hardware Framework
    class VulkanWindow
    class VulkanDevice
    class VulkanSwapchain
    class VulkanRenderer
    class VulkanPipeline

    %% 3. Scene Objects & Asset Management
    class GameObject
    class Camera
    class VulkanModel
    class ObjLoader

 %% Ownership Relationships
    VulkanApp *-- VulkanWindow
    VulkanApp *-- VulkanDevice
    VulkanApp *-- VulkanSwapchain
    VulkanApp *-- VulkanRenderer
    VulkanApp *-- VulkanPipeline
    VulkanApp o-- GameObject
    VulkanApp *-- Camera

%% Hardware & Pipeline Dependencies
    VulkanSwapchain --> VulkanDevice : Created from / Recreated on
    VulkanPipeline --> VulkanDevice : Creates Graphics Pipeline On
    VulkanRenderer --> VulkanDevice : Submits Command Buffers To
    VulkanRenderer --> VulkanSwapchain : Acquires / Outputs Images To
    VulkanRenderer --> VulkanPipeline : Binds Graphics Pipeline State

    %% Asset Loading & Scene Management
    VulkanModel --> VulkanDevice : Allocates Memory Buffers On
    GameObject --> VulkanModel : Holds Reference to Mesh
    ObjLoader ..> VulkanModel : Parses files to construct
    VulkanApp ..> ObjLoader : Triggers Asset Loads