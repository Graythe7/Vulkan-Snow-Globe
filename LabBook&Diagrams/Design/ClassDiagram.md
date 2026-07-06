```mermaid
classDiagram
    %% CORE ENGINE & LIFECYCLE
    class main { <<Entry Point>> }
    class VulkanApp { <<Core>> }
    class VulkanDevice { <<Core>> }
    class VulkanWindow { <<Core>> }
    class VulkanRenderer { <<Core>> }
    class VulkanSwapchain { <<Core>> }

    %% RENDER SYSTEMS
    class RenderSystem { <<System>> }
    class GlobeSystem { <<System>> }
    class DayNightCycleSystem { <<System>> }
    class GroundSystem { <<System>> }
    class ParticleSystem { <<System>> }

    %% SCENE ENTITIES & CONTROL
    class GameObject { <<Entity>> }
    class Camera { <<Utility>> }
    class MovementController { <<Utility>> }
    class AppController { <<Utility>> }
    class FrameInfo { <<Data Packet>> }

    %% GRAPHICS ASSETS & RESOURCES
    class VulkanModel { <<Asset>> }
    class VulkanTexture { <<Asset>> }
    class VulkanPipeline { <<Asset>> }
    class Buffer { <<Asset>> }

    %% PIPELINE SERVICES & LOADERS
    class ObjLoader { <<Service>> }
    class Descriptors { <<Service>> }

    %% --- CORE OWNERSHIP ---
    main ..> VulkanApp : instantiates & runs
    VulkanApp *-- VulkanWindow : owns
    VulkanApp *-- VulkanDevice : owns
    VulkanApp *-- VulkanRenderer : owns
    VulkanApp *-- GameObject : aggregates
    VulkanRenderer *-- VulkanSwapchain : owns
    VulkanApp *-- AppController : owns

    %% --- SYSTEM DISPATCHING ---
    VulkanApp *-- RenderSystem : instantiates
    VulkanApp *-- GlobeSystem : instantiates
    VulkanApp *-- DayNightCycleSystem : instantiates
    VulkanApp *-- GroundSystem : instantiates
    VulkanApp *-- ParticleSystem : instantiates

    %% --- PIPELINE BINDINGS ---
    RenderSystem ..> VulkanPipeline : binds
    GlobeSystem ..> VulkanPipeline : binds
    DayNightCycleSystem ..> VulkanPipeline : binds
    GroundSystem ..> VulkanPipeline : binds
    ParticleSystem ..> VulkanPipeline : binds

    %% --- ENTITIES & ASSETS ---
    GameObject --> VulkanModel : shares geometry
    GlobeSystem --> VulkanModel : shares geometry
    GroundSystem *-- VulkanModel : owns heightmesh
    DayNightCycleSystem *-- VulkanModel : owns celestial mesh
    
    VulkanModel *-- Buffer : stores VBO/IBO
    ParticleSystem *-- Buffer : builds dynamic point arrays
    
    GlobeSystem *-- VulkanTexture : encapsulates sampler
    GroundSystem *-- VulkanTexture : binds displacement
    VulkanTexture ..> VulkanDevice : maps memory to
    VulkanModel ..> ObjLoader : parses via

    %% --- RENDER LOOP & INPUT FLOW ---
    AppController ..> VulkanApp : modifies control flags
    MovementController ..> GameObject : mutates transform
    VulkanApp ..> FrameInfo : creates per-frame
    
    %% Systems consuming the per-frame packet
    RenderSystem ..> FrameInfo : consumes
    GlobeSystem ..> FrameInfo : consumes
    DayNightCycleSystem ..> FrameInfo : consumes
    GroundSystem ..> FrameInfo : consumes
    ParticleSystem ..> FrameInfo : consumes
    
    FrameInfo --> Camera : references

    %% --- DESCRIPTOR MANAGEMENT ---
    RenderSystem ..> Descriptors : layout definitions
    GlobeSystem ..> Descriptors : layout definitions
    GroundSystem ..> Descriptors : layout definitions