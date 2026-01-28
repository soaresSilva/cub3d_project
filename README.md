# cub3d — Raycasting Engine in C

A simple 3D raycasting engine inspired by **Wolfenstein 3D**, developed from scratch in C using SDL3. This project implements the **DDA (Digital Differential Analyzer)** algorithm for real-time rendering.

## ✨ Features

- Raycasting engine for real-time 3D rendering from a 2D map
- DDA algorithm for efficient ray–wall collision detection
- Smooth player movement with wall sliding
- Modular architecture (Engine, Player, Map, Main)
- Performance-oriented design using structs and low-level pixel buffers

## 🛠️ Technologies

- **C language** — manual memory management and performance focus
- **SDL3** — window creation, input handling, and rendering
- **Linear algebra and trigonometry** for camera rotation and perspective projection

## 🚀 Build and Run

### Requirements (Windows — MSYS2 / MinGW64)

- MSYS2 installed
- GCC (MinGW64)
- SDL3

Install dependencies:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-sdl3 mingw-w64-x86_64-pkg-config
```

### Compilation

Using Makefile:

```bash
make
```

Or manually:

```bash
gcc src/*.c -o cub3d.exe -I./include $(pkg-config --cflags --libs sdl3)
```

### Execution

```bash
./cub3d.exe
```

## 📁 Project Structure

```
cub3d/
├── include/
├── src/
├── obj/
├── Makefile
└── README.md
```

## 👤 Author

Developed by **Alisson Silva**

Personal project focused on C programming and graphics engines

---

⭐ If you found this project interesting, consider giving it a star!