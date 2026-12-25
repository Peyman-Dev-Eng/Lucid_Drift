<div align="center">

# Lucid Drift

**An experimental 2D game engine and editor built with C++23 and OpenGL.**

[Repository](https://github.com/Peyman-Dev-Eng/Lucid_Drift) · [Issue Tracker](https://github.com/Peyman-Dev-Eng/Lucid_Drift/issues)

![Lucid Drift Preview](docs/gifs/preview.gif)

*Build the systems. Shape the geometry. Create your world.*

</div>

---

## Overview

Lucid Drift is an independently developed 2D game-engine project written primarily in C++23. It is an ongoing exploration of engine architecture, real-time rendering, geometry processing, entity and component management, and editor tooling.

The project aims to grow into a flexible foundation for independent game development. Its current purpose, however, is broader than providing a ready-to-ship engine: it is also a long-term engineering project focused on understanding and implementing the systems that sit beneath a game editor and runtime.

The engine currently uses OpenGL for rendering, GLFW for window and context management, GLAD for OpenGL function loading, GLM for mathematical operations, and Dear ImGui for its editor interface. The codebase is under active development. APIs, internal structures, and workflows may change as systems are redesigned and stabilized.

> [!WARNING]
> **Development status: experimental.** Lucid Drift is not currently presented as a production-ready engine. Some systems are incomplete, some algorithms require additional validation, and the project does not guarantee performance, stability, or compatibility across all hardware and operating systems.

## Project goals

The long-term direction of Lucid Drift is to provide a customizable 2D development environment while keeping the underlying systems understandable and extensible.

Current engineering goals include:

- Building a maintainable rendering architecture for geometric shapes and textured objects.
- Improving rendering throughput through batching and efficient GPU-buffer updates.
- Developing geometry processing and triangulation utilities for convex and concave shapes.
- Establishing clear ownership and lifecycle rules for entities, components, scenes, and GPU resources.
- Developing collision detection and spatial filtering for increasingly complex scenes.
- Improving editor workflows for inspecting scenes, entities, components, and project files.
- Refining build, diagnostics, and project-configuration workflows.

These are development goals, not a claim that every area is complete.

## Technology

| Area | Technology |
|:--|:--|
| Language | C++23; C23 is also enabled for C sources |
| Graphics API | OpenGL 4.6 Core Profile |
| Window and context | GLFW |
| OpenGL function loading | GLAD |
| Mathematics | GLM and project-specific geometry utilities |
| Editor interface | Dear ImGui |
| Image loading | stb_image |
| Build system | CMake |
| Build tool used in development | Ninja |
| Data/configuration support | nlohmann/json and fmt |

The project includes third-party source code in the `ThirdParty/` directory. Refer to the relevant upstream projects and their licenses for third-party components.

## Current systems and capabilities

The following describes the implementation areas present in the current development branch. A listed system should not be interpreted as feature-complete or production-tested.

### Rendering

- OpenGL-based rendering for geometric shapes and textured objects.
- Vertex Array Object (VAO) and Vertex Buffer Object (VBO) management.
- Dynamic GPU-buffer allocation, reallocation, and data updates.
- A shape-rendering path that groups compatible consecutive geometry into batches based on shader sources and rendering state.
- Per-entity shader-source management and GLSL compilation/linking workflows.
- Uniform discovery and storage for supported GLSL uniform types.
- A separate texture-rendering path with texture, VAO, and VBO binding management.
- Framebuffer-based rendering infrastructure for editor viewports and render targets.

Batch rendering and resource updates are actively evolving. In particular, entity-specific shader parameters, batch compatibility, buffer compaction, and resource lifecycle behavior still require further validation.

### Geometry and triangulation

- 2D position and color data types.
- Shape geometry represented by point collections.
- Triangulation utilities intended to support convex and concave polygons.
- Line-thickness geometry with Bevel, Miter, and Round join approaches.
- Geometry helper functions for operations such as cross products, sign checks, and convexity-related tests.

The supported input constraints and numerical edge cases of these algorithms are still being refined. Do not assume every self-intersecting, degenerate, or otherwise invalid polygon is handled correctly.

### Entities, components, and scenes

- Scene and actor management.
- An entity-component structure with a registry and separately stored component collections.
- Components for geometry, transforms, colliders, shape rendering, textures, and texture rendering.
- Entity ID generation and reuse management.
- Scene-level component access and render-data preparation.

The current ECS is an evolving custom implementation. It should not be described as a complete archetype-based ECS, and component storage, lookup cost, and entity/component destruction are areas for ongoing improvement.

### Camera and transforms

- 2D transform utilities.
- Camera position, movement, zoom, and view/projection matrix support.
- Infrastructure for following a target shape.
- Viewport-aware rendering support.

Camera behavior, coordinate conversion, and viewport edge cases remain under development.

### Collision detection and spatial filtering

- Collision-query infrastructure for polygonal entities.
- Point-in-polygon testing.
- Segment-based intersection checks.
- Circle-radius-based broad approximations for selected geometry cases.
- A grid-based world-filtering subsystem intended to reduce the number of potential entity pairs considered by collision queries.

These collision algorithms are experimental. Correctness for parallel edges, collinear segments, degenerate polygons, containment, and other boundary cases must not be assumed without testing. The spatial-filtering grid is also subject to changes as its performance and result handling are improved.

### Editor and development tools

- An editor interface built with Dear ImGui.
- Project-file browsing infrastructure.
- Source-document editing integration.
- Scene and actor inspection workflows.
- Shader-source editing and reload infrastructure.
- Logging, assertions, and exception utilities to help diagnose engine behavior.
- Experimental project-setting read/write support.

The editor is still evolving. Its layout, interaction model, and project workflow may change.

### Texture and image support

- Image loading through stb_image.
- Texture-related entity components.
- Texture rendering and UV-related helper infrastructure.

The asset pipeline, texture lifecycle, and broader resource-management model are not yet considered complete.

## What is not complete

The following areas are not claimed as finished, production-ready features:

- A complete physics simulation system.
- A production-ready collision pipeline with comprehensive correctness tests.
- A finished audio playback and mixing system.
- A complete animation framework.
- A finalized asset-import and asset-management pipeline.
- A stable, versioned scene serialization format.
- A complete cross-platform packaging and distribution workflow.
- A stable public API with compatibility guarantees.

Some of these areas may have initial files, prototypes, or partial infrastructure in the source tree. Their presence does not mean the feature is implemented end to end.

## Repository structure

The main source code is organized under `Main/`:

```text
Main/
├── Engine/
│   ├── API/             # Engine-facing API
│   ├── Components/      # Entity component types
│   ├── Functions/       # Shared geometry and utility functions
│   ├── Renderer/        # Shape, texture, and framebuffer rendering
│   ├── SubSystems/      # Supporting engine subsystems
│   └── System/          # Core, scenes, ECS, input, camera, collision, etc.
├── EngineLibraries/     # Project-specific mathematical/data types
└── ...                  # Build configuration and supporting source

ThirdParty/              # Vendored third-party dependencies
```

This is a high-level map, not an exhaustive listing of every directory.

## Build requirements

### General requirements

- A 64-bit operating system.
- A C++ compiler with usable C++23 support.
- CMake 4.3 or newer on non-Windows platforms; the current Windows configuration requests CMake 3.24 or newer.
- A graphics driver capable of creating an **OpenGL 4.6 Core Profile** context.
- The project dependencies listed below.

A successful compilation does not guarantee that the active GPU driver can create the requested OpenGL context at runtime.

### Linux — Arch Linux

Install the commonly required packages:

```bash
sudo pacman -S --needed \
  base-devel git cmake ninja \
  glfw glm fmt nlohmann-json onetbb \
  mesa libglvnd
```

The graphics-driver packages required for OpenGL 4.6 depend on the GPU and driver stack in use. The packages above are a starting point, not a guarantee that every system has a suitable OpenGL implementation.

Clone the development branch:

```bash
git clone --branch engine --single-branch \
  https://github.com/Peyman-Dev-Eng/Lucid_Drift.git
cd Lucid_Drift
```

Configure and build:

```bash
cmake -S . -B build-linux -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug

cmake --build build-linux --parallel
```

When the build completes successfully, the executable is expected at:

```bash
./build-linux/Lucid_Drift
```

Run it from the repository root so that relative project and asset paths resolve as expected.

### Windows

Use a recent Visual Studio installation with C++ desktop development tools, a supported C++23 compiler, and CMake 3.24 or newer.

From a Visual Studio Developer PowerShell, configure with the Visual Studio generator:

```powershell
cmake -S . -B build-windows -G "Visual Studio 17 2022" -A x64
cmake --build build-windows --config Debug --parallel
```

The current CMake configuration uses CMake FetchContent as a fallback for some dependencies on Windows. The commands above describe the intended build path; a successful Windows build and runtime environment should be verified on the target machine.

### Important checkout dependency note

The current `Main/CMakeLists.txt` contains an unconditional `add_subdirectory()` reference to:

```text
ThirdParty/vector_data_struct
```

It also links the `CVECTOR` target. However, the current `.gitignore` excludes that directory, and it is not included in the repository checkout. Therefore, a fresh clone may fail during CMake configuration unless this dependency is supplied locally.

This repository setup must be corrected before the project can offer a fully reproducible clean-checkout build. Do not interpret the build commands above as proof that a fresh clone is currently self-contained.

## Development workflow

The primary development branch is `engine`.

Because the project is under active development:

- Expect internal APIs and data structures to change.
- Treat experimental systems as work in progress.
- Rebuild after pulling changes that affect CMake configuration or third-party dependencies.
- Report reproducible bugs with the operating system, compiler version, CMake version, GPU/driver details, build command, steps to reproduce, and the first relevant error message.
- Avoid relying on undocumented internal behavior as a stable public API.

## Contributing and feedback

Lucid Drift is currently an independently developed project. Bug reports, focused fixes, and well-reasoned architectural feedback are welcome.

Before proposing a large change, describe the problem it solves and the subsystem it affects. For bug reports, provide a minimal reproduction whenever possible. This makes it easier to distinguish an implementation defect from an incomplete or unsupported feature.

- **Issues:** [GitHub Issues](https://github.com/Peyman-Dev-Eng/Lucid_Drift/issues)
- **Repository:** [Peyman-Dev-Eng/Lucid_Drift](https://github.com/Peyman-Dev-Eng/Lucid_Drift)

## License

Lucid Drift is distributed under the **MIT License**, together with the additional project terms described in [`ADDITIONAL-TERMS.md`](ADDITIONAL-TERMS.md).

Read both [`LICENSE`](LICENSE) and [`ADDITIONAL-TERMS.md`](ADDITIONAL-TERMS.md) before redistributing the project or substantial portions of its source code. Third-party dependencies may have separate licenses and notices.

---

<div align="center">

### Lucid Drift

*An engine built one system at a time.*

**Still growing. Always drifting forward.**

</div>