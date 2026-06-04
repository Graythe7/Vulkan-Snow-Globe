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

    %% Ownership Relationships (What belongs to what)
    VulkanApp *-- VulkanWindow : Owns Window Context
    VulkanApp *-- VulkanDevice : Owns Logical GPU Handle
    VulkanApp *-- VulkanSwapchain : Owns Presentation Images
    VulkanApp *-- VulkanRenderer : Owns Render Loop Controls
    VulkanApp *-- VulkanPipeline : Owns Shader Configuration
    VulkanApp o-- GameObject : Manages List of Scene Entities

    %% Usage / Reference Relationships (What talks to what)
    VulkanRenderer --> VulkanDevice : Records Draw Commands To
    VulkanRenderer --> VulkanSwapchain : Outputs Finished Frames To
    VulkanPipeline --> VulkanDevice : Creates Graphics Pipeline On
    VulkanModel --> VulkanDevice : Allocates Memory Buffers On
    
    GameObject --> "0..*" VulkanModel : Instantiates Transformed Copies Of
    VulkanApp ..> ObjLoader : Parses Text Files Via
    VulkanApp ..> Camera : Updates View Target Matrices Via