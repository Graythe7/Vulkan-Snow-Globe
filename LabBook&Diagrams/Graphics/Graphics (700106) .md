# Graphics (700106)

---

## Critique the algorithms

### Geometry representation and processing

Geometry is handled by loading `.obj` files and parsing them into a standard `Vertex` struct containing position, color, normal, and UV coordinates. The engine utilizes staging buffers to transfer vertex and index data into device local memory. The pipeline supports indexed rendering , which optimizes vertex processing by preventing the duplication of shared vertices.

### Shading and lighting

The lighting model currently supports a single point light alongside ambient lighting. The fragment shader utilizes a basic Lambertian diffuse calculation using the dot product of the fragment's normal and the direction to the light. It also features physically accurate light attenuation based on the inverse square law (`1.0 / dot(directionToLight, directionToLight)`). Currently, there is no specular highlight component (such as Blinn-Phong) implemented to simulate shiny surfaces.

### Shadow generation

Shadow generation is entirely absent from the current implementation. To render shadows accurately, the engine would need an additional render pass to generate a depth map from the point light's perspective (a shadow map) before the main color pass.

## Application objects and their graphics representation

Explain how application objects and their graphics representation are connected; discuss the
advantages/disadvantages of your approach

- **Connection:** Application objects are encapsulated within the `GameObject` class, which associates a unique ID and a spatial `TransformComponent` (translation, rotation, scale) with a visual representation. The graphics representation itself is handled via a `std::shared_ptr<VulkanModel>`. During the render loop, the renderer iterates through active `GameObjects`, binding their associated model and pushing their transform matrix to the GPU.
- **Advantages:** Utilizing a `shared_ptr` for the `VulkanModel` is highly memory-efficient, allowing multiple entities (e.g., a forest of trees) to point to the exact same vertex and index buffers on the GPU without redundant memory allocation.
- **Disadvantages:** This object-oriented approach relies on an array/map of distinct objects, meaning each entity still requires its own separate `vkCmdDraw` call. This setup is not cache-friendly and will create a severe CPU bottleneck if the entity count grows.

Explain how application-object behaviour is updated and how these updates are propagated to the graphics representation

Behavior updates happen linearly on the CPU inside the main application loop. The engine calculates `frameTime` using `std::chrono` to ensure framerate-independent movement. This delta time is passed to controllers, modifying the `TransformComponent` of relevant objects (like the camera). To propagate these changes to the graphics layer, the updated transform is converted into a `glm::mat4` model matrix. This matrix, alongside the normal matrix, is dynamically injected into the vertex shader using Vulkan Push Constants (`push.modelMatrix`) on every draw call. Global matrices like view and projection are updated per-frame and propagated via a Global Uniform Buffer Object (UBO).

Discuss potential extensions (especially with respect to non-implemented items from the advanced feature list) as well as potential scalability issues

The primary scalability issue is the reliance on single draw calls per entity. If the scene scales to thousands of objects, the CPU overhead of binding pipelines and issuing individual draw commands will bottleneck the application.

- **Extension 1:** Implementing GPU Instancing (`vkCmdDrawIndexed` with an `instanceCount > 1`) would allow rendering thousands of identical meshes (like foliage) in a single draw call.
- **Extension 2:** Moving from a forward renderer to a Deferred Shading pipeline would decouple geometry rendering from lighting. This would resolve the lighting scalability issue, allowing the scene to handle hundreds of dynamic point lights without a severe performance penalty.

What feature (not necessarily mentioned before) would you have liked to add?

To achieve a highly stylized visual aesthetic, leaning away from photorealism and toward dark whimsical or painterly styles the addition of a dedicated cel-shading (toon shading) pass alongside an outline rendering system would be incredibly valuable. Modifying the fragment shader to discretize the lighting into distinct color bands, combined with an inverted-hull technique or a Sobel filter post-processing pass to generate dynamic mesh outlines, would provide the technical foundation needed to replicate the distinct visual flair seen in classic stylized animation and media.