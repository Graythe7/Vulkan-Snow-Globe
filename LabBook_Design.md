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
        -vulkanRenderer : VulkanRenderer
        -globalPool : unique_ptr~DescriptorPool~
        -gameObjects : vector~GameObject~
        +VulkanApp()
        +~VulkanApp()
        +run() void
        -loadGameObjects() void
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

    class PointLightSystem {
        -vulkanDevice : VulkanDevice&
        -vulkanPipeline : unique_ptr~VulkanPipeline~
        -pipelineLayout : VkPipelineLayout
        +PointLightSystem(device: VulkanDevice&, renderPass: VkRenderPass, globalSetLayout: VkDescriptorSetLayout)
        +render(frameInfo: FrameInfo&) void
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
    }

    class GlobalUbo {
        +projectionView : glm::mat4
        +lightDirection : glm::vec3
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

    VulkanApp ..> Camera : creates on stack & calculates projection
    VulkanApp ..> MovementController : creates on stack
    VulkanApp ..> GameObject : creates viewerObject instance on stack
    VulkanApp ..> RenderSystem : instantiates inside loop execution scope
    VulkanApp *-- PointLightSystem : instantiates on stack in run()

    VulkanApp *-- Buffer : allocates globalUboBuffer (Uniform Buffer Layer)
    VulkanApp ..> FrameInfo : constructs packet on stack per iteration
    VulkanApp ..> GlobalUbo : structures CPU frame memory
    VulkanApp *-- DescriptorPool : owns context resources (unique_ptr)
    VulkanApp ..> DescriptorSetLayout : defines layout topologies using Builder
    VulkanApp ..> DescriptorWriter : handles variable data registration sequences

    MovementController ..> GameObject : mutates transform (Dependency)

    GameObject *-- TransformComponent : contains
    GameObject --> VulkanModel : references shared geometry
    VulkanModel *-- Vertex : Nested Struct

    RenderSystem ..> Camera : reads projection matrix (Dependency)
    RenderSystem ..> GameObject : processes and draws (Dependency)
    RenderSystem *-- VulkanPipeline : contains (unique_ptr)
    RenderSystem ..> FrameInfo : consumes transformation pipelines (Dependency)
    RenderSystem ..> DescriptorSetLayout : pipeline layout definitions (Dependency)

    PointLightSystem ..> FrameInfo : additive light billboard pass (Dependency)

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
    VulkanModel --> VulkanDevice : references (Dependency)

    Buffer --> VulkanDevice : targets memory pages

    DescriptorWriter --> DescriptorSetLayout : references rules
    DescriptorWriter --> DescriptorPool : targets allocations
    DescriptorSetLayout --> VulkanDevice : references
    DescriptorPool --> VulkanDevice : references