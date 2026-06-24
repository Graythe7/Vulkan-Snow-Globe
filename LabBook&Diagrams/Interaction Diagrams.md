<!-- These interaction diagrams model how your key components collaborate during critical runtime operations. -->

```mermaid
sequenceDiagram
    autonumber
    actor User
    participant M as main
    participant App as VulkanApp
    participant Win as VulkanWindow
    participant Dev as VulkanDevice
    participant Ren as VulkanRenderer

    User->>M: Execute Binary
    M->>App: Instantiate VulkanApp()
    activate App
    App->>Win: Create Window Context
    App->>Dev: Initialize Vulkan Device (Passes Window)
    App->>Ren: Initialize Renderer (Passes Window & Device)
    App->>App: loadGameObjects() (Populates Scene)
    deactivate App
    M->>App: run()
```

```mermaid
sequenceDiagram
    autonumber
    participant App as VulkanApp
    participant Ren as VulkanRenderer
    participant Cam as Camera
    participant RS as RenderSystem
    participant PLS as PointLightSystem

    loop Until Window Closes
        App->>Ren: beginFrame()
        activate Ren
        Ren-->>App: Return VkCommandBuffer
        deactivate Ren

        App->>Cam: Update Perspective / Projection Matrix
        App->>App: Construct FrameInfo Packet (Buffer, Camera, CommandBuffer)

        App->>Ren: beginSwapChainRenderPass(CommandBuffer)
        
        App->>RS: renderGameObjects(FrameInfo, gameObjects)
        activate RS
        RS->>RS: Bind Pipeline & Draw Game Objects
        deactivate RS
        
        App->>PLS: render(FrameInfo)
        activate PLS
        PLS->>PLS: Render Light Billboards
        deactivate PLS

        App->>Ren: endSwapChainRenderPass(CommandBuffer)
        App->>Ren: endFrame() (Submit & Present Graphics Queue)
    end
    