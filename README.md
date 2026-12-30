# THE KEYS OF SHADOWS

**THE KEYS OF SHADOWS** is an individual, student-directed Computer Graphics and Animation project: a first-person OpenGL dungeon adventure about exploring three maze environments, finding keys, and opening an exit portal.

> **Project status:** Individual university project, developed with AI assistance from an inherited GLCrawler/GpO codebase. See [PROJECT_PROVENANCE.md](PROJECT_PROVENANCE.md) for the development and attribution record.

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)](https://isocpp.org/) [![OpenGL](https://img.shields.io/badge/OpenGL-3D%20graphics-5586A4)](https://www.opengl.org/) [![CMake](https://img.shields.io/badge/build-CMake-064F8C)](https://cmake.org/) [![License](https://img.shields.io/badge/source-MIT-green)](LICENSE.md)

## Project overview

A shadowed dungeon surrounds the player with textured corridors, torchlight, and a marked exit. Explore the selected map, collect its three keys, then approach the exit to activate the portal and complete the run. The active ghost-like pursuer is disabled; maze collision and other existing systems remain.

### Gameplay

- First-person movement, mouse look, sprinting, collision against maze walls, and a minimap.
- Three included maps: `data/map.txt`, `data/map2.txt`, and `data/map3.txt`.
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

## Computer Graphics concepts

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

## Screenshots

Screenshots must show the current game build. No new screenshots are included yet because desktop capture was unavailable in the implementation environment. The inherited repository image has been removed from this README; it is not used as project evidence. Capture actual views of the main menu, gameplay, key collection, and portal/victory before treating this section as complete.

## Challenges and solutions

The inherited gameplay source combined UI, state transitions, level data, save handling, and rendering. The project now separates level catalog, screen flow, save validation, frontend UI, and objective feedback into small modules while retaining the existing gameplay renderer and CMake executable target. The active chasing ghost remains disabled, and its legacy model is identified separately in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Development and provenance

This is an individual project directed by **Kamrun Nahar Nila** and implemented with AI assistance. It is based on an inherited GLCrawler/GpO codebase; inherited source, maps, framework, and assets are not claimed as wholly original student work. See [PROJECT_PROVENANCE.md](PROJECT_PROVENANCE.md) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details and credits.

Repository: [nila18-code/THE-KEYS-OF-SHADOWS](https://github.com/nila18-code/THE-KEYS-OF-SHADOWS)

## License and acknowledgements

The original [MIT license](LICENSE.md) and its copyright notice are preserved. Third-party dependency and asset acknowledgements, including the A* ISC license and unresolved sample mesh provenance, are documented in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
