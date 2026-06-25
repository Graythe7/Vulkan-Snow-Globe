```mermaid
classDiagram
    %% CORE ENGINE & LIFECYCLE
    class VulkanApp { <<Core>> }
    class VulkanDevice { <<Core>> }
    class VulkanWindow { <<Core>> }
    class VulkanRenderer { <<Core>> }
    class VulkanSwapchain { <<Core>> }

    %% RENDER SYSTEMS
    class RenderSystem { <<System>> }
    class PointLightSystem { <<System>> }

    %% SCENE ENTITIES & CONTROL
    class GameObject { <<Entity>> }
    class Camera { <<Utility>> }
    class MovementController { <<Utility>> }
    class FrameInfo { <<Data Packet>> }

    %% GRAPHICS ASSETS & RESOURCES
    class VulkanModel { <<Asset>> }
    class VulkanTexture { <<Asset>> }
    class VulkanPipeline { <<Asset>> }
    class Buffer { <<Asset>> }

    %% PIPELINE SERVICES & LOADERS
    class ObjLoader { <<Service>> }
    class DescriptorWriter { <<Service>> }
    class DescriptorPool { <<Service>> }
    class DescriptorSetLayout { <<Service>> }

    %% --- CORE OWNERSHIP ---
    VulkanApp *-- VulkanWindow : owns
    VulkanApp *-- VulkanDevice : owns
    VulkanApp *-- VulkanRenderer : owns
    VulkanApp *-- GameObject : aggregates
    VulkanRenderer *-- VulkanSwapchain : owns

    %% --- SYSTEM DISPATCHING ---
    VulkanApp *-- RenderSystem : instantiates
    VulkanApp *-- PointLightSystem : instantiates
    RenderSystem ..> VulkanPipeline : binds
    PointLightSystem ..> VulkanPipeline : binds
    RenderSystem ..> GameObject : draws

    %% --- ENTITIES & ASSETS ---
    GameObject --> VulkanModel : shares geometry
    VulkanModel *-- Buffer : stores VBO/IBO
    VulkanModel ..> ObjLoader : parses via
    VulkanTexture ..> VulkanDevice : maps memory to

    %% --- RENDER LOOP FLOW ---
    VulkanApp ..> FrameInfo : creates per-frame
    RenderSystem ..> FrameInfo : consumes
    PointLightSystem ..> FrameInfo : consumes
    FrameInfo --> Camera : references
    MovementController ..> GameObject : mutates transform

    %% --- DESCRIPTOR MANAGEMENT ---
    VulkanApp *-- DescriptorPool : owns global pool
    DescriptorWriter --> DescriptorSetLayout : maps rules
    DescriptorWriter --> DescriptorPool : targets allocation
