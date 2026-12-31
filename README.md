# THE KEYS OF SHADOWS

**THE KEYS OF SHADOWS** is an individual, student-directed Computer Graphics and Animation project: a first-person OpenGL dungeon adventure about exploring three maze environments, finding keys, and opening an exit portal.

> **Project status:** Individual university project, developed with AI assistance from an inherited GLCrawler/GpO codebase. See [PROJECT_PROVENANCE.md](PROJECT_PROVENANCE.md) for the development and attribution record.

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)](https://isocpp.org/) [![OpenGL](https://img.shields.io/badge/OpenGL-3D%20graphics-5586A4)](https://www.opengl.org/) [![CMake](https://img.shields.io/badge/build-CMake-064F8C)](https://cmake.org/) [![License](https://img.shields.io/badge/source-MIT-green)](LICENSE.md)

## Student Name and ID

- **Student:** Kamrun Nahar Nila
- **Student ID:** 2023200000436
- **Project type:** Individual university project; student-directed and AI-assisted

## Project Overview and Introduction

A shadowed dungeon surrounds the player with textured corridors, torchlight, and a marked exit. Explore the selected map, collect its three keys, then approach the exit to activate the portal and complete the run. The active ghost-like pursuer is disabled; maze collision and other existing systems remain.

## Project Objectives

- Explore three maze layouts using first-person movement and the minimap.
- Find each map's three keys and reach its exit portal.
- Demonstrate the required OpenGL primitives, transforms, geometry, lighting, and texture mapping in the actual game.

## Implemented functionalities and features

- First-person movement, mouse look, sprinting, collision against maze walls, and a minimap.
- Three included maps: `data/maze_map.txt`, `data/maze_map_2.txt`, and `data/maze_map_3.txt`.
- Three collectible keys per map. HUD feedback confirms collection and tells the player when the exit is ready.
- The exit is locked until all keys are collected. Approaching the exit activates its door and portal sequence.
- Save and Continue restore the selected level, player position and view, health, stamina state, elapsed run time, and key collection state.
- Main menu, map selection, settings, instructions, pause, victory, and game-over screens.
- Torch lighting, textured dungeon materials, animated key/torch/portal elements, and particle effects.

## Controls

| Input | Action |
|---|---|
| W / A / S / D | Move |
| Mouse | Look |
| Left Shift | Sprint |
| Esc | Pause or resume |
| F11 | Toggle fullscreen |
| Walk near a key | Collect it |
| Collect all three keys, then approach the marked exit | Activate the exit portal |

## Menu and progress

**New Game** starts a fresh run. **Level Selection** offers the three maps shipped with the project. **Continue** is available when a save exists and restores saved progress. Settings and instructions are available from the main menu; Esc opens the in-game pause menu. Victory and Game Over screens provide restart, return-to-menu, and exit actions.

The save is stored at `build/bin/savegame.txt` when launched from the build directory. It is a local convenience save, not a portable or cloud save.

## Computer Graphics concepts used

These concepts are used in the rendered game. The portal module contains the purpose-built OpenGL primitive demonstrations; the minimap and environment show transformations and textured 3D geometry.

| Requirement | In-game implementation |
|---|---|
| GL_POINTS | Particle system renders animated particles (`src/particle_system.cpp`). |
| GL_LINES | Portal rune spokes (`src/portal.cpp`). |
| GL_LINE_LOOP | Portal floor rune ring (`src/portal.cpp`). |
| GL_LINE_STRIP | Animated portal swirl (`src/portal.cpp`). |
| GL_TRIANGLES | Portal surfaces and environment geometry (`src/portal.cpp`, `src/GPO_proyecto_final.cpp`). |
| GL_TRIANGLE_FAN | Portal floor rune disc (`src/portal.cpp`). |
| GL_TRIANGLE_STRIP | Portal's low-poly spherical core (`src/portal.cpp`). |
| 2D shapes and transformations | ImGui menu/HUD and minimap markers; placement and rotation are transformed in `src/GPO_proyecto_final.cpp`. |
| 3D objects and transformations | Maze surfaces, imported keys/door/torches, and portal; model matrices translate, rotate, and scale them across gameplay modules. |
| Circle drawing | Portal floor rune disc and ring are generated from circular vertices (`src/portal.cpp`). |
| Sphere drawing | Portal core is tessellated into a low-poly sphere using a triangle strip (`src/portal.cpp`). |
| Lighting | Player and torch point lights, flicker, and scene shading (`src/lighting.cpp`, `src/torch_module.cpp`). |
| Texture mapping | Dungeon material textures and imported model textures (`src/GPO_proyecto_final.cpp`, `src/door.cpp`, `src/key_module.cpp`, `src/torch_module.cpp`). |

The portal geometry becomes visible when the player meets the key objective and activates the exit. Particles and lighting are visible during normal gameplay. Provenance notes distinguish inherited systems from later student-directed, AI-assisted changes.

## Implementation details

The existing maze renderer and gameplay orchestration remain in `src/GPO_proyecto_final.cpp`. UI rendering, game flow, map metadata, save validation/storage, and objective messages are separated into `src/frontend_ui.cpp`, `src/game_state.cpp`, `src/level_catalog.cpp`, `src/save_system.cpp`, and `src/objective_feedback.cpp`. The portal's additional primitive demonstrations are in `src/portal.cpp`; they appear only after the player collects all three keys and approaches the exit.

## Build and run on Windows

Requirements: Windows, Visual Studio with the C++ desktop workload, CMake, and an OpenGL-capable graphics driver. The repository includes its dependencies as Git submodules and source directories.

From the repository root in PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release --target gpo_proyecto_final
Set-Location build
.\bin\Release\gpo_proyecto_final.exe
```

Run from `build` so the executable can resolve the relative `bin/data` resources. To configure and run the focused logic tests:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target game_logic_tests
ctest --test-dir build -C Release --output-on-failure
```

## Project screenshots

No screenshot files are included yet. The inherited repository image is not used as project evidence. For authentic screenshots, launch the Release game from `build`, then use Snipping Tool to save `screenshots/main-menu.png` from the initial menu, `screenshots/gameplay.png` after starting a map, `screenshots/key-collection.png` while the key pickup notification is visible, and `screenshots/portal-or-victory.png` after collecting all three keys and approaching the marked exit. Keep the game window visible in each capture.

## Git/GitHub repository

[nila18-code/THE-KEYS-OF-SHADOWS](https://github.com/nila18-code/THE-KEYS-OF-SHADOWS) — active development history is on `project-history`; `main` and the earlier feature branch are retained. This is an individual project, so no group-member branches or contributions are claimed.

## Challenges Faced and Their Solutions

The inherited gameplay source combined UI, state transitions, level data, save handling, and rendering. The project now separates level catalog, screen flow, save validation, frontend UI, and objective feedback into small modules while retaining the existing gameplay renderer and CMake executable target. The active chasing ghost remains disabled, and its legacy model is identified separately in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The main implementation challenge was keeping the inherited maze/gameplay code stable while separating UI, state transitions, map metadata, save handling, and feedback. The focused tests cover those extracted logic boundaries; full interactive GUI coverage is not automated.

## Development and provenance

This is an individual project directed by **Kamrun Nahar Nila** and implemented with AI assistance. It is based on an inherited GLCrawler/GpO codebase; inherited source, maps, framework, and assets are not claimed as wholly original student work. See [PROJECT_PROVENANCE.md](PROJECT_PROVENANCE.md) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details and credits.

Repository: [nila18-code/THE-KEYS-OF-SHADOWS](https://github.com/nila18-code/THE-KEYS-OF-SHADOWS)

## Conclusion

The project combines maze exploration and key collection with practical OpenGL demonstrations embedded in the game. Its inherited foundation, student direction, AI assistance, and third-party materials are documented rather than presented as wholly original student authorship.

## License and acknowledgements

The original [MIT license](LICENSE.md) and its copyright notice are preserved. Third-party dependency and asset acknowledgements, including the A* ISC license and unresolved sample mesh provenance, are documented in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
