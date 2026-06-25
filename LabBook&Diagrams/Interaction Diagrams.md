```mermaid
sequenceDiagram
    participant App as VulkanApp
    participant Window as VulkanWindow
    participant Renderer as VulkanRenderer
    participant R_Sys as RenderSystem
    participant Entity as GameObject
    participant Model as VulkanModel

    Note over App: Start of main game loop
    loop While Window is not closing
        App->>Window: shouldClose()
        
        Note over App: 1. Frame Acquisition
        App->>Renderer: beginFrame()
        activate Renderer
        Renderer-->>App: Returns CommandBuffer (or nullptr)
        deactivate Renderer

        Note over App: 2. State & Camera Updates
        App->>App: Update Camera & Input
        App->>App: Update Global UBO

        Note over App: 3. Render Pass Execution
        App->>Renderer: beginSwapChainRenderPass(CommandBuffer)
        
        App->>R_Sys: renderGameObjects(FrameInfo)
        activate R_Sys
        loop For each Entity
            R_Sys->>Entity: getTransform().mat4()
            R_Sys->>Entity: getModel()
            R_Sys->>Model: bind(CommandBuffer)
            R_Sys->>Model: draw(CommandBuffer)
        end
        R_Sys-->>App: Done
        deactivate R_Sys
        
        Note over App: (PointLightSystem executes similarly)

        Note over App: 4. Frame Presentation
        App->>Renderer: endSwapChainRenderPass(CommandBuffer)
        App->>Renderer: endFrame()
    end
