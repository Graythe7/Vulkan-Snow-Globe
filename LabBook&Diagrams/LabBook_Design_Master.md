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
        -appController : AppController
        -vulkanRenderer : VulkanRenderer
        -globalPool : unique_ptr~DescriptorPool~
        -renderSystem : unique_ptr~RenderSystem~
        -pointLightSystem : unique_ptr~PointLightSystem~
        -globeSystem : unique_ptr~GlobeSystem~
        -groundSystem : unique_ptr~GroundSystem~
        -particleSystem : unique_ptr~ParticleSystem~
        -gameObjects : map~id_t, GameObject~
        -m_resetFlag : bool
        +VulkanApp()
        +~VulkanApp()
        +run() void
        -loadGameObjects() void
        -triggerFireOnObject(objectId: id_t) void
    }
    class VulkanRenderer {
        -window : VulkanWindow&
        -device : VulkanDevice&
        -swapchain : unique_ptr~VulkanSwapchain~
        -commandBuffers : vector~VkCommandBuffer~
        -currentImageIndex : uint32_t
        -currentFrameIndex : int
        -isFrameStarted : bool
        +VulkanRenderer(window: VulkanWindow&, device: VulkanDevice&)
        +~VulkanRenderer()
        +getSwapChainRenderPass() VkRenderPass
        +isFrameInProgress() bool
        +getCurrentCommandBuffer() VkCommandBuffer
        +getFrameIndex() int
        +beginFrame() VkCommandBuffer
        +endFrame() void
        +beginSwapChainRenderPass(commandBuffer: VkCommandBuffer) void
        +endSwapChainRenderPass(commandBuffer: VkCommandBuffer) void
        -createCommandBuffers() void
        -freeCommandBuffers() void
        -recreateSwapchain() void
    }

    class Camera {
        -projectionMatrix : glm::mat4
        +setOrthographicProjection(left: float, right: float, top: float, bottom: float, near: float, far: float) void
        +setPerspectiveProjection(fovy: float, aspect: float, near: float, far: float) void
        +getProjection() const glm::mat4&
    }

    class MovementController {
        +keys : KeyMappings
        +moveSpeed : float
        +lookSpeed : float
        +moveInPlaneXZ(window: GLFWwindow*, dt: float, gameObject: GameObject&) void
    }

    class AppController {
        -keys : KeyMappings
        +processInput(app: VulkanApp&, window: GLFWwindow*) void
    }

    class RenderSystem {
        -device : VulkanDevice&
        -pipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        +RenderSystem(device: VulkanDevice&, renderPass: VkRenderPass, globalSetLayout: VkDescriptorSetLayout)
        +~RenderSystem()
        +renderGameObjects(frameInfo: FrameInfo&, gameObjects: vector~GameObject~&) void
        -createPipelineLayout() void
        -createPipeline(renderPass: VkRenderPass) void
    }

    class GlobeSystem {
        -device : VulkanDevice&
        -insidePipeline : unique_ptr~VulkanPipeline~
        -outsidePipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        -globeModel : shared_ptr~VulkanModel~
        -globeTexture : unique_ptr~VulkanTexture~
        -m_scale : float
        -m_position : glm::vec3
        +GlobeSystem(device: VulkanDevice&, rp: VkRenderPass, globalLayout: VkDescriptorSetLayout, texLayout: VkDescriptorSetLayout)
        +loadGlobe(modelPath: string, texturePath: string, layout: DescriptorSetLayout&, pool: DescriptorPool&) void
        +render(frameInfo: FrameInfo&, cameraPosition: const glm::vec3&) const void
        +getScale() float
    }

    class DayNightCycleSystem {
        -device : VulkanDevice&
        -pipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        -sunModel : unique_ptr~VulkanModel~
        -moonModel : unique_ptr~VulkanModel~
        -m_timeOfDay : float
        -m_timeSpeedFactor : float
        -m_cycleDuration : float
        -m_globeRadius : float
        -m_lightDistance : float
        +DayNightCycleSystem(device: VulkanDevice&, rp: VkRenderPass, layout: VkDescriptorSetLayout, radius: float, dist: float)
        +update(frameTime: float, ubo: GlobalUbo&) void
        +increaseTimeSpeed(factor: float) void
        +decreaseTimeSpeed(factor: float) void
        -createPipelineLayout(globalSetLayout: VkDescriptorSetLayout) void
        -createPipeline(renderPass: VkRenderPass) void
        -m_currentWeather : WeatherType
        +update(frameTime: float, ubo: GlobalUbo&) void
        +getWeather() WeatherType
        +render(frameInfo: FrameInfo&, ubo: const GlobalUbo&) const void
    }

    class GroundSystem {
        -device : VulkanDevice&
        -pipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        -groundModel : shared_ptr~VulkanModel~
        -groundTexture : unique_ptr~VulkanTexture~
        +GroundSystem(device: VulkanDevice&, rp: VkRenderPass, globalLayout: VkDescriptorSetLayout, texLayout: VkDescriptorSetLayout)
        +loadGround(texturePath: string, layout: DescriptorSetLayout&, pool: DescriptorPool&) void
        +render(frameInfo: FrameInfo&) const void
        -createPipelineLayout(globalLayout: VkDescriptorSetLayout, texLayout: VkDescriptorSetLayout) void
        -createPipeline(renderPass: VkRenderPass) void
        -createGroundModel() void
    }

    class ParticleSystem {
        -device : VulkanDevice&
        -pipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        -vertexBuffer : unique_ptr~Buffer~
        -particles : vector~Particle~
        -activeParticles : uint32_t
        +ParticleSystem(device: VulkanDevice&, rp: VkRenderPass, globalLayout: VkDescriptorSetLayout)
        +update(dt: float, weather: WeatherType, cameraPosition: const glm::vec3&) void
        +render(frameInfo: FrameInfo&) const void
        +emitFire(position: const glm::vec3&, radius: float, count: int) void
    }

    class VulkanTexture {
        -vulkanDevice : VulkanDevice&
        -textureImage : VkImage
        -textureImageMemory : VkDeviceMemory
        -textureImageView : VkImageView
        -textureSampler : VkSampler
        -descriptorSet : VkDescriptorSet
        +VulkanTexture(device: VulkanDevice&, filePath: string)
        +buildDescriptorSet(layout: DescriptorSetLayout&, pool: DescriptorPool&) void
        +descriptorInfo() VkDescriptorImageInfo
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
        -vertexBuffer : unique_ptr~Buffer~
        -indexBuffer : unique_ptr~Buffer~
        -vertexCount : uint32_t
        -indexCount : uint32_t
        -hasIndexBuffer : bool
        +VulkanModel(device: VulkanDevice&, vertices: const vector~Vertex~&)
        +static createModelFromFile(device: VulkanDevice&, filepath: string) unique_ptr~VulkanModel~
        +bind(commandBuffer: VkCommandBuffer) void
        +draw(commandBuffer: VkCommandBuffer) void
    }

    class Builder {
        +vertices : vector~Vertex~
        +indices : vector~uint32_t~
        +loadModel(filepath: string) void
    }

    class ObjLoader {
        +static loadModel(filepath: string, outData: ObjModelData&, outError: string&) bool
    }

    class ObjModelData {
        +vertices : vector~Vertex~
        +indices : vector~uint32_t~
    }

    class Vertex {
        +position : glm::vec3
        +color : glm::vec3
        +static getBindingDescriptions() vector~VkVertexInputBindingDescription~
        +static getAttributeDescriptions() vector~VkVertexInputAttributeDescription~
    }

    class GameObject {
        +model : shared_ptr~VulkanModel~
        +color : glm::vec3
        +transform : TransformComponent
        -id : id_t
        +static createGameObject() GameObject
        +getId() id_t
        +getEnvironmentalState() EnvironmentalState&
    }

    class TransformComponent {
        +translation : glm::vec3
        +scale : glm::vec3
        +rotation : glm::vec3
        +mat4() glm::mat4
    }

    class Buffer {
        -device : VulkanDevice&
        -mapped : void*
        -buffer : VkBuffer
        -memory : VkDeviceMemory
        -bufferSize : VkDeviceSize
        -instanceCount : uint32_t
        -instanceSize : VkDeviceSize
        +Buffer(device: VulkanDevice&, instanceSize: VkDeviceSize, count: uint32_t, usage: VkBufferUsageFlags, properties: VkMemoryPropertyFlags, alignment: VkDeviceSize)
        +map(size: VkDeviceSize, offset: VkDeviceSize) VkResult
        +unmap() void
        +writeToIndex(data: void*, index: int) void
        +flushIndex(index: int) VkResult
        +getBuffer() const VkBuffer
    }

    class FrameInfo {
        +frameIndex : int
        +frameTime : float
        +commandBuffer : VkCommandBuffer
        +camera : Camera&
        +globalDescriptorSet : VkDescriptorSet
        +gameObjects : map~id_t, GameObject~&
    }

    class GlobalUbo {
        +projection : glm::mat4
        +view : glm::mat4
        +ambientLightColor : glm::vec4
        +sunPosition : glm::vec3
        +sunColor : glm::vec4
        +moonPosition : glm::vec3
        +moonColor : glm::vec4
        +sunScale : float
        +moonScale : float
    }

    class DescriptorSetLayout {
        -device : VulkanDevice&
        -descriptorSetLayout : VkDescriptorSetLayout
        +getDescriptorSetLayout() VkDescriptorSetLayout
    }

    class DescriptorPool {
        -device : VulkanDevice&
        -descriptorPool : VkDescriptorPool
        +allocateDescriptor(layout: VkDescriptorSetLayout, descriptor: VkDescriptorSet&) bool
        +freeDescriptors(descriptors: vector~VkDescriptorSet~&) void
        +resetPool() void
    }

    class DescriptorWriter {
        -setLayout : DescriptorSetLayout&
        -pool : DescriptorPool&
        -writes : vector~VkWriteDescriptorSet~
        +DescriptorWriter(setLayout: DescriptorSetLayout&, pool: DescriptorPool&)
        +writeBuffer(binding: uint32_t, bufferInfo: VkDescriptorBufferInfo*) DescriptorWriter&
        +writeImage(binding: uint32_t, imageInfo: VkDescriptorImageInfo*) DescriptorWriter&
        +build(set: VkDescriptorSet&) bool
        +overwrite(set: VkDescriptorSet&) void
    }

    main ..> VulkanApp : instantiates & runs
    VulkanApp *-- VulkanWindow : contains (Composition)
    VulkanApp *-- VulkanDevice : contains (Composition)
    VulkanApp *-- VulkanRenderer : contains
    VulkanApp *-- GameObject : aggregates asset list (vector)
    VulkanApp *-- RenderSystem : executes main render pass
    VulkanApp *-- DayNightCycleSystem : manages dynamic celestial systems (unique_ptr)
    VulkanApp *-- GlobeSystem : executes conditional background/foreground pass
    VulkanApp *-- GroundSystem : contains (unique_ptr)
    VulkanApp *-- ParticleSystem : contains (unique_ptr)
    VulkanApp *-- AppController : contains (Composition)

    VulkanApp ..> Camera : creates on stack & calculates projection
    VulkanApp ..> MovementController : processes navigation on stack
    VulkanApp ..> GameObject : creates viewerObject instance on stack
    VulkanApp ..> RenderSystem : instantiates inside loop execution scope

    VulkanApp *-- Buffer : allocates globalUboBuffer (Uniform Buffer Layer)
    VulkanApp ..> FrameInfo : constructs packet on stack per iteration
    VulkanApp ..> GlobalUbo : structures CPU frame memory
    VulkanApp *-- DescriptorPool : owns context resources (unique_ptr)
    VulkanApp ..> DescriptorSetLayout : defines layout topologies using Builder
    VulkanApp ..> DescriptorWriter : handles variable data registration sequences

    AppController ..> VulkanApp : modifies control state flags (Dependency)
    MovementController ..> GameObject : updates structural translation nodes (Dependency)
    
    GameObject *-- TransformComponent : contains
    GameObject --> VulkanModel : references shared geometry
    VulkanModel *-- Vertex : Nested Struct

    RenderSystem ..> Camera : reads projection matrix (Dependency)
    RenderSystem ..> GameObject : processes and draws (Dependency)
    RenderSystem *-- VulkanPipeline : contains (unique_ptr)
    RenderSystem ..> DescriptorSetLayout : pipeline layout definitions (Dependency)

    GlobeSystem *-- VulkanTexture : encapsulates image sampler resources (unique_ptr)
    GlobeSystem --> VulkanModel : shares geometry allocations (shared_ptr)
    GlobeSystem ..> FrameInfo : samples texture bindings into active pass
    GlobeSystem --> VulkanDevice : couples descriptor rules

    DayNightCycleSystem *-- VulkanModel : uniquely owns orbital visual meshes (unique_ptr)
    DayNightCycleSystem *-- PointLightPushConstants : Nested Layout Struct
    DayNightCycleSystem ..> PointLightPushConstants : loads active vertex offsets
    DayNightCycleSystem ..> GlobalUbo : mutates astronomical parameters (Dependency)
    DayNightCycleSystem ..> FrameInfo : reads draw recording channels (Dependency)
    DayNightCycleSystem --> VulkanDevice : context layout links
    
    GroundSystem *-- VulkanTexture : binds displacement fields (unique_ptr)
    GroundSystem *-- VulkanModel : manages heightmesh buffers (shared_ptr)
    ParticleSystem *-- Buffer : builds dynamic point arrays
    
    VulkanApp ..> WeatherType : evaluates simulation branches
    DayNightCycleSystem --> WeatherType : modifies active season flags
    ParticleSystem ..> WeatherType : branches particle layout styles

    RenderSystem ..> FrameInfo : Dependency
    GroundSystem ..> FrameInfo : Dependency
    ParticleSystem ..> FrameInfo : Dependency
    DayNightCycleSystem ..> FrameInfo : Dependency
    
    FrameInfo --> GameObject : provides accessible context reference

    VulkanTexture --> VulkanDevice : loads binary image layers to local VRAM

    VulkanRenderer ..> VulkanDevice : references
    VulkanRenderer *-- VulkanSwapchain : contains (unique_ptr)

    VulkanModel --> VulkanDevice : references
    VulkanModel *-- Builder : Nested Struct/Helper
    VulkanModel ..> Builder : constructed via
    VulkanModel *-- Buffer : wraps vertexBuffer & indexBuffer (Composition)
    Builder ..> ObjLoader : calls for asset processing
    ObjLoader ..> ObjModelData : populates structural outputs

    VulkanPipeline ..> Vertex : queries matrix layout descriptions

    VulkanDevice --> VulkanWindow : references (Dependency)
    VulkanSwapchain --> VulkanDevice : references (Dependency)
    VulkanPipeline --> VulkanDevice : references (Dependency)

    Buffer --> VulkanDevice : targets memory pages

    DescriptorWriter --> DescriptorSetLayout : references rules
    DescriptorWriter --> DescriptorPool : targets allocations
    DescriptorSetLayout --> VulkanDevice : references
    DescriptorPool --> VulkanDevice : references
