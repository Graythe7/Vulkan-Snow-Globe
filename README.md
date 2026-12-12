# Vulkan Snow Globe

A real-time 3D scene built from scratch with **Vulkan and C++17**: a desert
inside a translucent globe, with a day/night cycle, weather and particle
effects. Created for the *C++ Programming and Design* and *Real-Time Graphics*
university modules.

![Gif](SnapShot/rtg.gif)

## Features

- **Vulkan renderer** with swapchain, pipelines, descriptor sets and
GLSL shaders compiled to SPIR-V at build time
- **Translucent globe** with a skybox, plus a textured ground plane
- **Day/night cycle** driving the sun and moon lighting
- **Particle system**: fire, rain and snow
- **Custom Wavefront OBJ loader**, no model-loading library
- **Scene configuration file** (`config/objects.cfg`) for placing objects
- Three cameras (overview, navigation, close-up)

## Controls

| Key | Action |
| --- | --- |
| `F1` / `F2` / `F3` | Switch camera |
| Arrow keys or `W A S D` | Rotate / move camera |
| `Q E` | Up & Down Movement |
| `F4` | Start fire particle effect |
| `T G` | Change time speed |
| `R` | Reset |
| `Esc` | Quit |

## Build

Requires CMake 3.14+, a C++17 compiler and the
Vulkan SDK (for `glslc`).
GLFW and GLM are downloaded automatically by CMake.

```
cmake -B build
cmake --build build
```

## Project structure

- `Vulkan*.cpp/.hpp`: device, swapchain, pipeline and renderer layer
- `*System.cpp/.hpp`: render systems (globe, ground, day/night, particles)
- `ObjLoader.cpp`: OBJ parser
- `shaders/`, `models/`, `textures/`, `config/`: assets
- `LabBook&Diagrams/`: design write-up with UML class and interaction diagrams

## Libraries

Vulkan, GLFW, GLM, stb_image.
