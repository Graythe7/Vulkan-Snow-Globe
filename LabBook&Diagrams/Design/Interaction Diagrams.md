```mermaid
sequenceDiagram
    participant App as VulkanApp
    participant Ctrl as AppController
    participant Window as VulkanWindow
    participant Renderer as VulkanRenderer
    participant DNC_Sys as DayNightCycleSystem
    participant R_Sys as RenderSystem
    participant Model as VulkanModel

    Note over App: Start of main game loop
    loop While Window is not closing
        App->>Window: shouldClose()
        
        Note over App: 1. Input Processing & State Updates
        App->>Ctrl: processInput(VulkanApp, GLFWwindow*)
        App->>DNC_Sys: update(frameTime, GlobalUbo)
        App->>App: Update Global UBO Buffer

        Note over App: 2. Frame Acquisition
        App->>Renderer: beginFrame()
        activate Renderer
        Renderer-->>App: Returns CommandBuffer (or nullptr)
        deactivate Renderer

        Note over App: 3. Render Pass Execution
        App->>Renderer: beginSwapChainRenderPass(CommandBuffer)
        
        Note over App: Render Systems Execution Loop (Globe, Ground, Particles, etc.)
        App->>DNC_Sys: render(FrameInfo, GlobalUbo)
        
        App->>R_Sys: renderGameObjects(FrameInfo)
        activate R_Sys
        loop For each GameObject / Mesh
            R_Sys->>Model: bind(CommandBuffer)
            R_Sys->>Model: draw(CommandBuffer)
        end
        R_Sys-->>App: Done
        deactivate R_Sys
        
        Note over App: (GroundSystem & ParticleSystem render similarly via FrameInfo)

        Note over App: 4. Frame Presentation
        App->>Renderer: endSwapChainRenderPass(CommandBuffer)
        App->>Renderer: endFrame()
    end