# Graphics (700106)

---

## Critique of the algorithms used

### Geometry representation and processing

The geometry manges through the `VulkanModel` class, which encapsulates an indexed triangle mesh by wrapping vertex and index allocations in a dedicated `Buffer` class. Mesh data layouts are statically defined within a `Vertex` struct and mapped directly to shader input layout channels, with external assets processed via  `ObjLoader` into vertex and index tables. 

During rendering, coordinates are dynamically transformed into clip space using vertex attribute matrices combined with instance specific push constants.

Specialized modules like the skybox shader modify this pipeline by stripping translation columns from the view matrix to keep the background centered on the camera, while using a `clipPos.xyww` structural to force depth configurations to $1.0$ so the skybox always renders behind active geometry.

**Advantages:** Indexed rendering avoids redundant vertex duplicates across shared edges, conserving VRAM. Storing transformations as push constants provides high performance with zero buffer binding overhead for drawing single elements.

**Disadvantages:** The system lacks higher-order acceleration structures or dynamic Level-of-Detail (LOD) components. Large polygon will encounter significant geometry processing pipelines without early mesh clustering or visibility culling.

### Shading and lighting

The framework implements a dynamic, time-of-day lighting model managed by the `DayNightCycleSystem`, which continuously updates a global uniform buffer with color variables and direction vectors for a rotating, simulated sun and moon. 

These celestial states are evaluated across custom forward rendering graphics pipelines to drive environment illumination dynamically. Standard geometry surfaces utilize a dual Blinn-Phong loop within the `phong_shading` fragment shader, which isolates individual directional rays to calculate accumulated Lambertian diffuse light, baseline ambient illumination and sharp specular reflections using a shininess exponent. 

For specialized rendering, the `translucent_globe` shader modifies this model by employing a halfway vector with an intense specular exponent and a fixed alpha modifier to simulate a 30% translucent glass sphere. Concurrently, the `skybox` shader samples a 2D equirectangular texture map using arc-tangent coordinates transformed from 3D world space directions.

**Advantages:** Centralizing the sun and moon parameters within the `DayNightCycleSystem` allows for smooth, synchronized transitions. Wrapping these parameters ensures that particles, terrain, and game objects all respond to the exact same astronomical positions during a frame.

**Disadvantages:** Because every fragment must compute light contributions from both the sun and the moon simultaneously, expanding this to support local point lights will quickly hit a performance bottleneck.

### Shadow generation

Geometric shadow mapping is currently not implemented. However, the engine achieves a foundational form of spatial modeling through standard diffuse surface orientation.

This visual distinction is driven entirely by angle-based lighting calculations, which scale illumination based on how directly a surface faces a celestial light source. Consequently, the contrast between light and dark surfaces creates the illusion of shadows.

**Advantages:** This approach provides a computationally cheap method to establish basic 3D form, orientation, and depth perception without requiring extra texture memory, render passes, or depth calculations.

**Disadvantages:** While an object can "shadow" its own back-facing sides, it cannot cast a shadow onto the ground beneath it or onto an adjacent game object. 

## Application objects and their graphics representation

---

Explain how application objects and their graphics representation are connected; discuss the
advantages/disadvantages of your approach

The application coordinates system entities through a Composition/Aggregation design pattern managed by `VulkanApp`. Within this model, the `GameObject` entity encapsulates spatial transformations inside a `TransformComponent` while merely holding a lightweight reference handle (`shared_ptr<VulkanModel>`) to point directly to static GPU vertex resource structures.

The subsystems, such as `RenderSystem` and `GlobeSystem`, operate as isolated handlers that accept lists of these game objects, extract their transformation matrices, bind the corresponding pipeline configurations, and issue draw calls through a centralized `FrameInfo` wrapper packet.

**Advantages:** Game logic remains decoupled from Vulkan bindings. Multiple objects can share a single `VulkanModel` instance, saving VRAM.

**Disadvantages:** The current structure relies on iterating over a `std::map<id_t, GameObject>`. This introduces cache misses during high-frequency loops because map pointers are scattered across arbitrary memory regions.

---

Explain how application-object behaviour is updated and how these updates are propagated to the graphics representation

State mutations and updates propagate sequentially through a specialized controller pipeline to synchronize application inputs with the GPU:

**Input Processing:** Raw window and keyboard inputs are monitored by `AppController` and `MovementController` to modify application flow and object `TransformComponent` properties based on frame time steps.

**Data Flow Pipeline:** This process follows a strict sequential progression: [Input System] → [MovementController] → [GameObject Transform] → [FrameInfo Packet] → [GPU Push Constants].

**GPU Propagation:** Every frame, systems like `DayNightCycleSystem` and `ParticleSystem` use these updates to mutate parameters within the CPU-side `GlobalUbo` layout. This uniform block is then written to host-visible memory pages via `Buffer::writeToIndex`, allowing rendering systems to construct a `FrameInfo` data packet that binds the global descriptors right before executing pipeline draw commands.

**Advantages:** Uniform data structures remain consistent. The pipeline minimizes CPU-to-GPU memory transfers by grouping global environment variables into a single uniform buffer update per frame.

**Disadvantages:** Single-threaded execution creates structural bottlenecks. Frame updates, buffer copying, and command recording occur sequentially on the main thread, leaving CPU cores underutilized.

---

Discuss potential extensions (especially with respect to non-implemented items from the advanced feature list) as well as potential scalability issues

**IMGUI Integration:** To provide an immediate UI overlay to adjust variables in real time like `m_timeSpeedFactor` or `WeatherType` states on the fly without restarting the application.

**Performance Statistics:** Implementing a dedicated statistics overlay to track frame time, FPS, CPU/GPU latency, active draw calls, active particle counts, and buffer instance metrics is critical for in-engine performance profiling and data-driven optimization.

**Scalability Issues:**

Massive CPU bottleneck caused by sequential iteration over game objects during command buffer recording. Along with individual draw call overhead. 

---

What feature (not necessarily mentioned before) would you have liked to add?

An extension I would like to add to the engine would be to populate the scene with a large number of diverse `GameObject` instances grouped into distinct functional sets. Instead of rendering static geometry with basic linear translations, each object classification would possess unique, independent behaviors and runtime animations.
