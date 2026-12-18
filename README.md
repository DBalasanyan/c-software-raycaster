# SoftwareRenderer (2.5D Raycasting Engine)

A lightweight, from-scratch **2.5D software rendering engine** inspired by *Wolfenstein 3D* and *Doom*, written in pure **C** using **SDL3** for window management and raw pixel buffer presentation.

![Screenshots](
<img width="799" height="596" alt="bricks" src="https://github.com/user-attachments/assets/40f3cc40-d582-49a3-9b8c-4bca92286d53" />
<img width="801" height="593" alt="bricks with minimap" src="https://github.com/user-attachments/assets/df528379-5c33-4fd8-b2d1-14bfe7f8ae11" />
)

---

## ✨ Features

* **DDA Raycasting:** Fast and mathematically exact grid-based wall casting without step artifacts, featuring directional side shading for depth perception.
* **Textured Floor & Ceiling (Floorcasting):** Horizontal scanline rendering with perspective-correct procedural textures.
* **Procedural Textures (`64x64`):** Built-in bitwise texture generator for brick walls, tiled floors, and ceiling panels stored directly in `uint32_t` ARGB buffers.
* **External Level Loader:** Parses custom map layouts from plain text files (`level1.txt`) without recompiling the engine.
* **Tactical Minimap:** Real-time 2D top-down map overlay with player position and ray direction indicator (toggleable via `Tab`).
* **Modular C Architecture:** Clean separation of concerns across `map`, `player`, `renderer`, and `main` modules.

---

## 🎮 Controls

| Key | Action |
| :--- | :--- |
| **`W` / `S`** | Move forward / backward |
| **`A` / `D`** | Rotate camera left / right |
| **`Tab`** | Hold to display 2D minimap |
| **`Esc`** | Quit application |

---

## 🚀 Quick Start (Windows)

You don't need a compiler to try the engine:
1. Download the latest archive from the **[Releases](../../releases)** page.
2. Extract `SoftwareRenderer.exe`, `SDL3.dll`, and `level1.txt` into the same folder.
3. Run `SoftwareRenderer.exe`.

---

## 🛠️ Building from Source

### Prerequisites
* **Visual Studio 2022** (with *Desktop development with C++* workload)
* **SDL3** development libraries (`include` and `lib\x64`)

### Build Steps
1. Clone the repository:
   ```bash
   git clone https://github.com
   ```
2. Open the solution (`.sln`) in Visual Studio.
3. Configure **Include Directories** (`SDL3/include`) and **Library Directories** (`SDL3/lib/x64`), and link `SDL3.lib`.
4. Build in **Release | x64** mode (`Ctrl + Shift + B`).
5. Ensure `SDL3.dll` and `level1.txt` are placed next to the compiled executable.

---

## 📂 Project Structure

```text
├── main.c          # Application entry point, SDL3 setup, main game loop
├── map.h / map.c   # External level file parser & collision grid queries
├── player.h / .c   # Player state, movement physics & AABB wall margin collision
├── renderer.h / .c # Software framebuffer, procedural textures, Floorcasting, DDA & minimap
└── level1.txt      # Editable 16x16 level layout
```
