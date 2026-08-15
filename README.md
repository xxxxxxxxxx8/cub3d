<p align="center">
  <img src="screan.png" alt="Cub3D - Raycasting Engine Screenshot" width="100%">
</p>

 
<h1 align="center">⚡ Cub3D — A Raycasting Engine in C</h1>

<p align="center">
  <b>A pseudo-3D game engine inspired by <i>Wolfenstein 3D</i>, written in C with MiniLibX.</b><br>
  <b>42 Rabat — <i>so_long</i> · <i>fract-ol</i> · <i>cub3D</i> project</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c">
  <img src="https://img.shields.io/badge/Graphics-MiniLibX-61DAFB?style=for-the-badge">
  <img src="https://img.shields.io/badge/Status-Complete-2ea44f?style=for-the-badge">
  <img src="https://img.shields.io/badge/42-Norm%20v4-000000?style=for-the-badge">
  <img src="https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-FFFFFF?style=for-the-badge">
</p>

---

## 📑 Table of Contents

- [🚀 Overview](#-overview)
- [✨ Features](#-features)
- [🛠️ Architecture](#️-architecture)
- [🗺️ Map Format (.cub)](#️-map-format-cub)
- [🎮 Controls](#-controls)
- [📸 Screenshots](#-screenshots)
- [🧰 How It Works (Under the Hood)](#-how-it-works-under-the-hood)
- [⚙️ Compilation & Usage](#️-compilation--usage)
- [📁 Project Structure](#-project-structure)
- [📚 References](#-references)
- [👥 Credits](#-credits)

---

## 🚀 Overview

**Cub3D** is a software-rendered **pseudo-3D engine** built entirely in **C** using the **MiniLibX** graphics library. It takes a simple **2D grid map** and transforms it into a real-time **3D first-person perspective** — the same technique used by classic 90s games like *Wolfenstein 3D*.

The engine casts **one ray per screen column**, detects the first wall each ray hits using the **DDA (Digital Differential Analysis)** algorithm, and renders a textured vertical strip for that column. The result is a fast, immersive 3D experience rendered in software — no GPU required.

> 🎯 This project is part of the **42 Common Core** curriculum. Its goal is to solidify skills in **raycasting math**, **parsing**, **event handling (hooks)**, **memory management**, and **the 42 Norm** (Version 4.1).

---

## ✨ Features

| Feature | Description |
|---|---|
| 🧭 **DDA Algorithm** | Efficient, grid-stepping ray-wall intersection detection — no expensive per-step trigonometry |
| 🎨 **Textured Walls** | XPM textures mapped per wall side (North / South / East / West) |
| 🌫️ **Depth Shading (Fog)** | Wall brightness fades linearly with distance for atmospheric depth |
| 🕶️ **Directional Shadows** | East/West walls rendered at 90% brightness to distinguish faces & corners |
| 🔬 **Sub-Pixel Precision** | `strip_width < 1.0` enables supersampling (multiple rays per pixel) to kill aliasing "staircase" artifacts |
| 🐟 **Fish-eye Correction** | Raw ray distance corrected by `cos(relative_angle)` to remove edge warping |
| 🏟️ **Custom Memory Arena** | All dynamic allocations go through a custom arena for one-pass cleanup & zero leaks |
| ⚡ **Optimized Trigonometry** | Pre-computed lookup tables + tangent caching for smooth performance on older hardware |
| 🧹 **42 Norm Compliant** | Strictly follows the 42 Norm (v4) — clean, modular, readable code |
| 🛡️ **Robust Parser** | Validates every identifier, color range, map boundary and player position with clear errors |

---

## 🛠️ Architecture

The project follows a **modular architecture** — "a simple and clear sequence of executed instructions" as required by the 42 project pedagogy.

```
┌─────────────┐    ┌──────────────┐    ┌──────────────┐    ┌─────────────┐
│  .cub file  │ →  │   Parser     │ →  │   Game       │ →  │  Renderer   │
│  (map)      │    │ (parse_*.c)  │    │  (game.c)    │    │ (render.c)  │
└─────────────┘    └──────────────┘    └──────┬───────┘    └──────┬──────┘
                                              │                    │
                                              │  hooks.c (input)   │
                                              ▼                    ▼
                                        ┌──────────────┐    ┌─────────────┐
                                        │  Player      │    │  Ray / Hit  │
                                        │  (movement)  │    │  (DDA)      │
                                        └──────────────┘    └─────────────┘
```

### 🧠 The Memory Philosophy: Stack vs. Arena

A **two-tier memory strategy** keeps the engine fast *and* leak-free:

- **The Stack** — Persistent game states (`t_game`, `t_player`, `t_settings`) and static buffers (like the `rays` array) stay on the stack for maximum speed.
- **The Arena** — Every dynamic allocation (window, images, textures, map data) is served by a custom **memory arena** (`src/arena/`). Alloc → use → `arena_destroy()` once. Instant, one-pass cleanup, no fragmentation, no leaks.

### 📐 Raycasting Logic (DDA)

Instead of stepping the ray in tiny increments, **DDA** walks the grid cell-by-cell:

1. **Pre-compute** the initial side distances and step directions for both axes.
2. **Step** the ray across horizontal and vertical grid lines, one cell at a time.
3. The **first wall cell hit** on either axis determines the distance.
4. **Fish-eye correction** — multiply the raw distance by the cosine of the ray's angle relative to the camera plane.
5. The hit **side** (N/S vs E/W) picks the texture and enables directional shading.

### 🎨 Rendering Pipeline

The render loop executes in three distinct phases each frame:

```
1. UPDATE  →  process input, move & rotate the player (delta-time based)
2. CAST    →  cast all rays, compute hit points & texture coordinates
3. DRAW    →  floor/ceiling scanlines → textured wall strips → depth shading
```

---

## 🗺️ Map Format (.cub)

A `.cub` file describes the scene: 4 wall textures, 2 colors, and a 2D grid map.

```
NO textures/wall_NO.xpm     ← North wall texture (XPM)
SO textures/wall_SO.xpm     ← South wall texture (XPM)
WE textures/wall_WE.xpm     ← West wall texture (XPM)
EA textures/wall_EA.xpm     ← East wall texture (XPM)
C 192,192,192               ← Ceiling color (RGB 0–255)
F 84,84,84                  ← Floor color (RGB 0–255)

111111111111111
100101000010001
110001N00000011             ← 'N' = player spawn, facing North
1000000000000111
111111111111111
```

| Symbol | Meaning |
|---|---|
| `1` | Wall (solid) |
| `0` | Empty space (walkable) |
| `N` / `S` / `E` / `W` | Player spawn position & starting direction |

The map must be **enclosed by walls** (`1`) and the parser will reject any file with invalid identifiers, out-of-range colors, or an unclosed map.

---

## 🎮 Controls

| Key | Action | Alt |
|---|---|---|
| `W` | Move forward | `↑` / `K` |
| `S` | Move backward | `↓` / `J` |
| `A` | Strafe left | `H` |
| `D` | Strafe right | `L` |
| `←` / `→` | Rotate view | — |
| `ESC` / `Q` | Quit | — |

---

## 📸 Screenshots

> In-game capture from `maps/map1.cub` — textured walls, depth shading and directional shadows in action.

![Cub3D Gameplay](screan.png)

*The engine renders one vertical textured strip per screen column in real time, entirely in software.*

---

## 🧰 How It Works (Under the Hood)

### 1. Parsing (`.cub` → `t_game`)

The parser reads the scene file line by line, validating:
- **Identifiers** — each texture/color line must start with a known token (`NO`, `SO`, `WE`, `EA`, `F`, `C`) followed by valid data.
- **Colors** — every RGB component must be an integer between `0` and `255`, separated by commas (no spaces).
- **Map** — only `0`, `1`, `N/S/E/W` are allowed; the map must be rectangular and fully **enclosed by walls**; exactly **one** player spawn must exist.
- **Errors** — any violation produces a clear, descriptive message and a graceful exit (no crashes, no leaks).

### 2. Raycasting (DDA)

For each of the `screen_width` columns the engine casts a single ray through the player's camera plane:

```
1. ray_dir = dir + plane * (2 * x / width - 1)
2. DDA steps the ray cell-by-cell across the grid:
     - if side_dist_x < side_dist_y → step in X, else step in Y
3. On wall hit: perpendicular distance avoids fish-eye distortion
4. Texture column chosen from the wall face (NO/SO/EA/WE)
5. Wall slice height = height / perp_dist  →  drawn centered on screen
```

### 3. Rendering Pipeline

Each frame runs three phases in order:

```
1. UPDATE  →  process input, move & rotate the player (delta-time based)
2. CAST    →  cast all rays, compute hit points & texture coordinates
3. DRAW    →  floor/ceiling scanlines → textured wall strips → depth shading
```

Every dynamic allocation lives in the custom **arena** (`src/arena/`), so cleanup is a single `arena_destroy()` — guaranteed zero leaks.

---

## ⚙️ Compilation & Usage

> **Requirements:** MiniLibX for your platform (Linux/X11 or macOS/Metal) + a C compiler (`cc`/`gcc`).

```bash
# 1. Clone the repository
git clone https://github.com/0-x-joseph/cub3d.git
cd cub3d

# 2. Compile the project
make

# 3. Run the engine with a map file
./cub3d maps/map1.cub
./cub3d maps/map2.cub
./cub3d maps/test.cub

# 4. (Optional) Build libft separately / full clean rebuild
make libft
make re
```

```bash
make clean     # remove object files
make fclean    # remove objects + binary + libft
make re        # full rebuild
```

---

## 📁 Project Structure

```
cub3d/
├── src/
│   ├── arena/          # Custom memory arena (init / mem / state)
│   ├── graphics/       # MiniLibX wrappers (window, image, texture, renderer)
│   ├── parser/         # .cub parser & validator (args, colors, textures, map)
│   ├── common.h        # Shared types & constants
│   ├── main.c          # Entry point: parse → init → run → cleanup
│   ├── game.c          # Game state & main loop
│   ├── hooks.c         # Keyboard / window event handlers
│   ├── player.c        # Movement & rotation logic
│   ├── ray.c / hit.c   # Ray casting (DDA) & wall-hit detection
│   ├── render.c        # 3D projection & drawing pipeline
│   ├── draw.c          # Floor / ceiling / wall strip rendering
│   └── settings.c      # Engine settings & constants
├── maps/               # Example .cub maps
├── textures/           # XPM wall textures (NO / SO / EA / WE)
├── libft/              # Custom standard-library replacement
└── Makefile
```

---

## 📚 References

The development of this engine was heavily inspired by these educational resources:

### Raycasting Theory & Tutorials

- **[Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html)** — The gold standard for understanding DDA, wall projection and floor casting.
- **[Pikuma — Build a Raycasting Engine](https://pikuma.com/courses/raycasting-engine-tutorial-algorithm-javascript)** — Excellent deep-dive into the math behind the projection plane and camera rotation.
- **[3DSage — Raycasting in C (YouTube)](https://www.youtube.com/watch?v=xW8skO7MFYw)** — Pure-C implementation insights for classic raycasting.
- **[Permadi — Raycasting Tutorial](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/)** — Classic step-by-step visual tutorial (textures, walls, floors, sprites).
- **[The DDA Algorithm](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))** — Math background of the grid-stepping line algorithm.
- **[Projection & Camera Plane Math](https://en.wikipedia.org/wiki/3D_projection)** — Perspective projection concepts used by the engine.

### Historical Context

- **[Wolfenstein 3D — Wikipedia](https://en.wikipedia.org/wiki/Wolfenstein_3D)** — Historical context of the original raycasting game.
- **[How "Wolfenstein 3D" Rendered Its 3D World (Fabien Sanglard)](https://fabiensanglard.net/gebbwolf3d/)** — In-depth technical breakdown of the original engine internals.

### Tools & Libraries

- **[MiniLibX Documentation](https://harm-smits.github.io/42docs/libs/minilibx)** — Official 42 docs for the graphics library.
- **[MiniLibX Man Pages](https://harm-smits.github.io/42docs/libs/minilibx/man)** — Low-level API reference for windows, images and events.

### 42 Project Subject

- **[cub3D — 42 Subject (PDF)](en.subject.pdf)** — The full official assignment specification included in this repository.

---

## 👥 Credits

| | |
|---|---|
| 👨‍💻 **ybouryal** | [GitHub](https://github.com/0-x-joseph) — Core engine, DDA raycasting, rendering |
| 👨‍💻 **0xC1ph3rX** | Parser, textures, maps, final polish |

Built at **[42 Rabat](https://1337.ma)** · ❤️ C · 2025

---

<p align="center">
  <i>Made with 🧱 and a lot of math</i>
</p>
