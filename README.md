# Lucid Drift

**An experimental 2D game engine and editor built with C++23 and
OpenGL.**

[Repository](https://github.com/Peyman-Dev-Eng/Lucid_Drift) · [Issue
Tracker](https://github.com/Peyman-Dev-Eng/Lucid_Drift/issues)

![Lucid Drift Preview](docs/gifs/preview.gif)

> Build the systems. Shape the geometry. Create your world.

------------------------------------------------------------------------

## Overview

Lucid Drift is an independently developed 2D game engine and editor
written primarily in C++23. The project explores engine architecture,
real-time rendering, geometry processing, entity and component
management, collision detection, and editor tooling.

The long-term goal is to develop a flexible foundation for independent
game development. The project is still experimental and is not
production-ready. Internal structures, APIs, and workflows may change as
development continues.

## Project Goals

-   Build a maintainable 2D rendering architecture.
-   Improve rendering throughput through batching and efficient GPU
    buffer updates.
-   Develop geometry-processing utilities and polygon triangulation.
-   Establish reliable ownership and lifecycle management for entities,
    components, and GPU resources.
-   Develop collision-detection algorithms and spatial filtering.
-   Build editor workflows for scenes, entities, components, and project
    files.
-   Improve build configuration, diagnostics, and development tooling.

These are development goals, not a claim that every system is complete.

## Technology Stack

  Area                      Technology
  ------------------------- ------------------------------
  Main language             C++23
  C sources                 C23
  Graphics API              OpenGL 4.6 Core Profile
  Window and input          GLFW
  OpenGL function loading   GLAD
  Mathematics               GLM
  Editor UI                 Dear ImGui
  Image loading             stb_image
  Build system              CMake
  Build generator           Ninja (recommended on Linux)
  JSON                      nlohmann/json
  Formatting                fmt
  Parallel algorithms       oneTBB

Third-party dependencies retain their respective licenses. See their
upstream projects for details.

## Current Systems and Capabilities

The following sections describe systems present in the source tree.
Their presence does not imply production readiness or complete
validation.

### Rendering

-   2D shape and texture rendering through OpenGL.
-   VAO and VBO management.
-   Dynamic GPU buffer allocation, reallocation, and data updates.
-   Shape batching for compatible consecutive geometry using matching
    shader sources and render state.
-   Per-entity shader-source configuration and GLSL compile/link
    handling.
-   Uniform discovery and storage for supported uniform types.
-   A separate texture-rendering path.
-   Framebuffer-backed editor viewport display through Dear ImGui.

**Current limitations:** batching, uniform ownership, buffer updates,
and GPU-resource lifecycle still require further validation. Uniform
values are currently stored at batch level; they should not be assumed
to be independently maintained for every entity in the same batch.

### Geometry and Triangulation

-   2D vertex and color data.
-   Geometry processing utilities, including cross-product, dot-product,
    sign, and convexity-related helpers.
-   Polygon triangulation intended to handle convex and concave input.
-   Line-thickness geometry with Bevel, Miter, and Round join
    approaches.

**Current limitations:** degenerate polygons, self-intersecting input,
numerical precision, and other geometric edge cases are not
comprehensively handled or guaranteed.

### Entity and Component Management

-   Scene and actor management.
-   A custom entity/component registry with separate component storage.
-   Components for transforms, colliders, geometry, shape rendering,
    textures, and texture rendering.
-   Entity identifiers and component lookup.
-   Scene-level access to actor and component data.

The current implementation is a custom ECS-like architecture; it is not
presented as a complete archetype-based ECS.

**Current limitations:** entity lookup, component removal, storage
consistency, and entity/component lifecycle management need further
work. Component removal must be validated across every component storage
before the ECS can be considered reliable.

### Camera and Transforms

-   2D camera movement and zoom.
-   View and projection matrix updates.
-   Transform calculations for geometry.
-   Camera controls integrated into the engine/editor loop.

**Current limitations:** camera behavior and transform edge cases remain
subject to change.

### Collision Detection and Spatial Filtering

-   Collision-detection utilities for 2D geometry.
-   Point-in-polygon and line-segment-related checks.
-   Circle/radius-based approximations.
-   Grid-based spatial filtering through `WorldFiltering`.

These systems are experimental. Parallel or collinear segments,
degenerate geometry, containment cases, duplicate spatial-query results,
and other edge cases require additional correctness testing.

### Editor and Development Tools

-   Dear ImGui-based editor interface.
-   Project file browsing.
-   Text-document editing and saving.
-   Scene and actor inspection workflows.
-   Shader-source editing and shader reload operations.
-   Logging, assertions, and exception utilities.

Some editor workflows and tools are still evolving and should not be
treated as stable public interfaces.

### Texture and Image Handling

-   Image loading through stb_image.
-   Texture components and texture-rendering infrastructure.
-   UV-related helper functionality.

A complete asset-import, asset-management, and resource-lifecycle
pipeline is not yet available.

## Incomplete or Planned Areas

The following should not be considered completed engine features:

-   A complete physics simulation.
-   A production-ready collision pipeline with comprehensive correctness
    tests.
-   A finished audio playback and mixing system.
-   A complete animation framework.
-   A finalized asset import and management pipeline.
-   Stable and versioned scene serialization.
-   Complete cross-platform packaging and distribution.
-   Stable public API and backward-compatibility guarantees.
-   Fully implemented project-settings persistence.

A prototype, declaration, or partially implemented subsystem does not
imply an end-to-end feature.

## Repository Structure

The high-level source layout is organized around the engine, its
subsystems, and supporting libraries. Exact paths may evolve during
development.

``` text
Lucid_Drift/
├── Main/
│   ├── Engine/
│   │   ├── API/
│   │   ├── Components/
│   │   ├── Functions/
│   │   ├── Renderer/
│   │   ├── SubSystems/
│   │   └── System/
│   └── EngineLibraries/
├── ThirdParty/
├── docs/
└── ...
```

## Build Requirements

-   A 64-bit operating system.
-   A C and C++ compiler with the required C23 and C++23 support.
-   CMake.
-   OpenGL 4.6 Core Profile-capable graphics hardware and drivers.
-   Required third-party dependencies.

A successful compilation does not guarantee that the current graphics
driver supports the requested OpenGL context at runtime.

### Linux (Arch Linux)

Install the system dependencies:

``` bash
sudo pacman -S --needed \
  base-devel git cmake ninja \
  glfw glm fmt nlohmann-json onetbb \
  mesa libglvnd
```

Clone the development branch:

``` bash
git clone --branch engine --single-branch \
  https://github.com/Peyman-Dev-Eng/Lucid_Drift.git

cd Lucid_Drift
```

Configure and build:

``` bash
cmake -S . -B build-linux -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug

cmake --build build-linux --parallel
```

Run the executable from the repository root so that relative project and
asset paths resolve as expected:

``` bash
./build-linux/Lucid_Drift
```

Package availability and OpenGL driver support can vary by system.

### Windows

The project contains a Windows CMake configuration and uses Visual
Studio-oriented build settings. However, the Windows dependency
configuration has not been fully validated. In particular, GLM target
discovery/linkage must be corrected and a clean Windows build must be
tested before this can be considered a supported, reproducible build
path.

The following is an illustrative configure/build sequence, not a
verified guarantee:

``` powershell
cmake -S . -B build-windows -G "Visual Studio 17 2022" -A x64
cmake --build build-windows --config Debug --parallel
```

## Important Checkout Dependency Note

The current CMake configuration adds the following local dependency:

``` text
ThirdParty/vector_data_struct
```

However, this directory is excluded from the repository checkout and is
not currently configured as a Git submodule. As a result, a fresh clone
may fail during CMake configuration unless this dependency is supplied
locally.

This repository setup issue must be resolved before a clean checkout can
be considered reproducibly buildable. Do not assume that cloning the
repository alone is sufficient to build the project.

## Development Workflow

-   The active development branch is `engine`.
-   Internal APIs and data structures may change without compatibility
    guarantees.
-   Experimental systems may be incomplete or temporarily unstable.
-   Reconfigure the project after relevant CMake or dependency changes.
-   When reporting a bug, include the operating system, compiler
    version, CMake version, GPU and driver information, build command,
    reproduction steps, and the first relevant error.

Please avoid relying on undocumented internal behavior as a stable
public API.

## Contributing and Feedback

Lucid Drift is an independently developed project. Bug reports, focused
fixes, and architectural feedback are welcome.

When opening an issue, please include:

-   The affected subsystem.
-   A clear description of the problem or proposed change.
-   Minimal reproduction steps where possible.
-   Relevant build, compiler, and runtime information.

Use the [Issue
Tracker](https://github.com/Peyman-Dev-Eng/Lucid_Drift/issues) for bugs
and focused technical discussions.

## License

Lucid Drift is distributed under the MIT License together with
additional project-specific terms in `ADDITIONAL-TERMS.md`.

Read both `LICENSE` and `ADDITIONAL-TERMS.md` before redistributing this
project or substantial portions of it. Third-party dependencies are
subject to their own licenses.

------------------------------------------------------------------------

*An engine built one system at a time.*

*Still growing. Always drifting forward.*