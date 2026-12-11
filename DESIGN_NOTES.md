# 🧩 Godot 2D — Known Pain Points & Design Debt

> A consolidated reference of friction points in Godot's 2D shape and UV workflow.
> Compiled from official proposals, GitHub issues, and developer community feedback.
> Kept here as design input for **Lucid Drift** — every item is a problem we aim to solve better.

---

## 📑 Table of Contents

- [📝 Vertex Editing & Management](#-vertex-editing--management)
- [🔗 UV Mapping & Texturing](#-uv-mapping--texturing)
- [✂️ Triangulation Weaknesses](#️-triangulation-weaknesses)
- [🛠️ Editor Workflow & Missing Tools](#️-editor-workflow--missing-tools)
- [💎 Summary](#-summary)

---

## 📝 Vertex Editing & Management

### ❌ No independent vertex add/remove
- In the `Polygon2D` editor, you **cannot add or remove a single vertex** from an existing polygon.
- The only way to change vertex count is to **redraw the entire polygon** — which loses prior work and often scrambles vertex ordering.
- **Impact:** Iterative shape refinement becomes extremely expensive.

### ❌ Inner vertices disable visual editing
- Once inner vertices are added (common for skeletal animation or complex UVs), **drag-and-drop vertex editing in the viewport stops working**.
- You must switch to the UV editor — but then you lose sight of how edits affect the final shape.
- **Impact:** Advanced workflows like skeletal animation become very difficult.

### ❌ Deleting vertices corrupts other polygons
- Deleting a vertex in the UV editor does **not** clean up or remap other polygon data referencing it.
- Result: one delete **breaks every associated polygon**, leaving invalid one/two-vertex polygons or dangling references.
- **Impact:** A simple delete operation can corrupt data in complex models.

---

## 🔗 UV Mapping & Texturing

### ❌ Vertices and UVs are two independent datasets
- Moving a vertex does **not** update its UV, and vice versa. They are completely separate arrays.
- **Impact:** After any geometry change, you must manually copy-paste the vertex array into the UV array to "re-project" — tedious and error-prone.

### ❌ No automatic 0–1 UV generation
- Auto-generated UVs (via code) are **not guaranteed to be in `[0, 1]` range**.
- Swapping the texture requires recomputing all UVs.
- Official proposal notes this differs from systems that default to `[0,1]` space.
- **Impact:** Dynamically generated geometry is hard to re-texture flexibly.

### ❌ No UV seam handling or radial mapping
- No built-in `Radial` or `CenteredEllipse` mapping modes for **ring/radial** texturing (planets, radars, dials).
- Hand-computation is possible, but the classic **UV seam problem** (texture break at wrap) requires custom shaders or vertex splitting.
- **Impact:** Implementing radial/ring textures is costly and error-prone.

### ❌ No built-in texture atlas UV computation
- `Polygon2D` UVs are in **texture pixel space**, not the `[0,1]` space used by shaders.
- Atlas workflows require manual offset/scale computation per region.
- **Impact:** Atlas-based workflows become very clunky.

---

## ✂️ Triangulation Weaknesses

### ❌ Inherent limits of Ear Clipping
- `Polygon2D` uses **Ear Clipping** for triangulation.
- It **cannot correctly handle self-intersecting polygons** — result is overlapping triangles or outright failure.
- **Impact:** Rendering becomes unpredictable for complex or imprecisely drawn shapes.

### ❌ Inconsistent behavior on degenerate input
- Collinear/degenerate vertex configurations produce inconsistent, confusing results.
- Community has proposed replacing Ear Clipping with **Monotone Triangulation**.
- **Impact:** Adds difficulty when debugging shape rendering.

---

## 🛠️ Editor Workflow & Missing Tools

### ❌ Undo/Redo broken in the UV editor
- In the `Polygon2D` UV editor, **`Ctrl+Z` does nothing**.
- Regression introduced in Godot 4.0; absent in 3.5.
- **Impact:** Any mistake during UV editing is unrecoverable.

### ❌ Grid snap is unreliable
- Creating/moving vertices with grid snap enabled **fails to reliably align** to grid points.
- Existing vertices can "jump" near grid points, requiring multiple clicks.
- **Impact:** Fatal for precision work (tile maps, modular design).

### ❌ No batch operations (copy/paste polygons)
- No copy/paste for **identical collision polygons** across many objects (e.g., tile maps).
- Must redraw every instance manually; later changes must be repeated everywhere.
- **Impact:** Repetitive work consumes significant time.

### ❌ No numeric input / precise control
- Bone weights offer only **color visualization**, no numeric input/display.
- Cannot precisely set or read per-bone influence percentages — far worse than tools like Spine.
- Inspector arrays are technically editable, but poorly suited for per-vertex precision.
- **Impact:** Professional-grade skeletal animation control is impossible.

---

## 💎 Summary

The friction clusters into three core tensions:

| # | Tension | What It Means |
|---|---------|---------------|
| 1 | **Fragmented data & experience** | Vertex and UV data are separate; editing tools (undo, snap) are unreliable → workflow full of friction |
| 2 | **Shaky algorithmic foundation** | Dependence on simple Ear Clipping makes complex shapes fragile, propagating instability upward |
| 3 | **Missing advanced workflows** | No native, integrated tools for skeletal animation, atlases, or radial UV |

---

## 🎯 Why This Matters for Lucid Drift

Designing early for:

- ✅ **Vertex–UV coupling** — geometry and UV stay in sync
- ✅ **Multi-mode UV mapping** — `BoundingBox` / `CenteredEllipse` / `Radial`
- ✅ **Robust triangulation** — handle concave and self-intersecting shapes gracefully

...means directly addressing the design debt existing tools have neglected.

Writing these pain points down is itself part of building an engine that is genuinely considerate of the developer's workflow.

---

<p align="right"><i>Last updated: ongoing — append as new friction points are discovered.</i></p>