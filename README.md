# THE KEYS OF SHADOWS
![C++](https://img.shields.io/badge/C++-17-blue) ![OpenGL](https://img.shields.io/badge/OpenGL-4.0.0-green) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://github.com/sfdez0/GLCrawler/blob/main/LICENSE.md)

THE KEYS OF SHADOWS is a first-person 3D dungeon crawler built with **OpenGL** as a university Computer Graphics project at MUII.

It features three playable maze maps, a first-run main menu, save and continue, real-time lighting with flickering torches, collectible keys, and a particle system for visual effects. The original chasing ghost is disabled while maze collision, the A* module, and other gameplay systems remain available.

The logic is structured around reusable maze, door, torch, key, portal, lighting, and particle modules. The former chasing ghost is not spawned. The A* pathfinding module remains in the project but is not used by an active enemy.

<div align="center">
  <img width="740" height="487" alt="unknown_2026 05 10-15 30_1" src="https://github.com/user-attachments/assets/777f4b65-1a7a-4653-9af9-eb8e8bb89b7e" />
</div>

---
  
## Features  
  
- [x] First-person movement (WASD) with mouse look and sprint (Shift)  
- [x] Z-Buffer 
- [x] BoundingBox collision detection against maze walls  
- [x] Texture mapping (walls, floor, ceiling)  
- [x] Pause menu and HUD via Dear ImGui  
- [x] Maze loading from `.txt` map files  
- [x] Dark-fog lighting (only areas near a light source are illuminated)  
- [x] Animated torches with flickering point lights  
- [x] Pseudo-Randomised light intensity  
- [x] Particle system
- [x] Local A\* pathfinding module retained; the chasing ghost is disabled
- [x] Key collection mechanic  
- [x] Victory and game-over screens with restart, main-menu, and exit actions
- [x] Main menu, level selection, English settings and instructions
- [x] Save and continue restores level, camera, health, stamina, elapsed time, and collected keys
  
---  
  
## Technology Stack  
  
| Component | Library / Technology | 
|:----------------|:---------------|  
| Graphics API | OpenGL |
| Windowing/Input | GLFW |
| Math | GLM |
| Model Loading | Assimp |
| UI | Dear ImGui |
| Pathfinding | A\* ([astar](https://github.com/daancode/a-star)) |
  
---  
  
## Prerequisites  
  
1. **GPU drivers** with OpenGL 4.0 support.  
2. **C++17 compiler**  
   - Linux: GCC/G++ 
   - Windows: Visual Studio 2019/2022
   - macOS: Xcode
3. **CMake ≥ 3.7** accessible from the terminal.  
  
---  
  
## Building  

All dependencies (GLFW, GLM, Assimp, GLAD, ImGui, AStar) are bundled under `libs/`.  
  
### Linux  
  
```bash  
mkdir build && cd build  
cmake .. -DOpenGL_GL_PREFERENCE=GLVND  
make -j4
```

### Windows (Visual Studio 2026 or newer)

Open this folder as a CMake project in Visual Studio, or run the following commands in a PowerShell terminal:

    cmake -S . -B build
    cmake --build build --config Release --target gpo_proyecto_final

---  

## Running

Run the executable with the build directory as the working directory so the relative bin/data assets resolve correctly:

    cd build
    .\bin\Release\gpo_proyecto_final.exe

On Linux, run ./bin/gpo_proyecto_final from the build directory. The save file is written to build/bin/savegame.txt when launched as shown above.

---
## Controls

| Key / Input | Action | 
|:------------|:-------|  
| W A S D | Move |
| Shift | Sprint |
| Mouse | Look around |
| ESC | Pause / resume |
| F11 | Toggle fullscreen mode |
| Walk close to a key / exit | Collect keys / enter the portal |
| Pause menu: Give Up (Game Over) | End the current run |

---  

## Graphics and Animation Concepts

- **3D geometry and transformations:** Maze walls and surfaces use reusable cube geometry with translation and scaling. The door, torches, and keys use imported 3D meshes.
- **Materials and texture mapping:** Brick, sand, and concrete materials use diffuse, normal, displacement, and ambient-occlusion maps.
- **Lighting and atmosphere:** The scene combines a player light, animated torch point lights, dark fog, and particle effects.
- **Camera and projection:** First-person mouse look drives a perspective camera with a depth buffer and resize-aware aspect ratio.
- **Animation:** Torches flicker, keys hover and rotate, and the exit door and portal use timed transitions.
- **Collision and object-oriented structure:** Player movement checks maze bounding boxes. Maze, key, torch, door, portal, and pathfinding logic are organized in reusable modules.
## Credits
- **Base framework:** [GitHub - gpo-framework](https://github.com/juanpebm/gpo-framework) by @juanpebm
- **[OpenGL](https://www.opengl.org/)**
- **[GLFW](https://www.glfw.org/)** - *License: zlib/libpng*
- **[GLM](glm.g-truc.net)** - *License: MIT*
- **[Assimp](https://www.assimp.org/)** - *License: BSD 3-clause*
- **[Dear ImGUI](https://github.com/ocornut/imgui)** by Omar Cornut - *License: BSD 3-clause*
- **Astar C++ algorithm:** [GitHub - a-star](https://github.com/daancode/a-star) by Damian Barczyński - *License: MIT*
- **3D Model conversion tool:** [Online 3D Viewer](https://3dviewer.net) by Viktor Kovacs - *(used as an external tool)*
- **Brick texture:** [Poly Haven - Castle Brick 02 Red](https://polyhaven.com/a/castle_brick_02_red) by Rob Tuytel - *License: CC0 1.0*
- **Concrete texture:** [Poly Haven - Concrete Floor Damaged 01](https://polyhaven.com/a/concrete_floor_damaged_01) by Rob Tuytel - *License: CC0 1.0*
- **Sand texture:** [Poly Haven - Sand 03](https://polyhaven.com/a/sand_03) by Charlotte Baglioni - *License: CC0 1.0*
- **Fire sprite:** [OpenGameArt - Animated Flame](https://opengameart.org/content/animated-flame) by @dorkster - *License: CC-BY-SA 3.0*
- **Door model:** [Sketchfab - Bunker Door](https://sketchfab.com/3d-models/bunker-door-153c7436da9b47e59f7539c1c54104f1) by @Skotchet - *License: CC BY 4.0*
- **Ghost model:** [Sketchfab - Cloth Ghost](https://sketchfab.com/3d-models/cloth-ghost-f4fc1cd448c04a809d106975cfa7011b) by @ANDRE - *License: CC BY 4.0*
- **Torch model:** [Sketchfab - Medieval Torch (worn)](https://sketchfab.com/3d-models/medieval-torch-worn-16e59c78217d42c195492089d7f398c5) by @reddification - *License: CC BY 4.0*
- **Key model:** [Sketchfab - Key](https://sketchfab.com/3d-models/key-99ee9ff58fd14cb19309da81d0b098c9) by @Gektark - *License: CC BY 4.0*

---  

## Authors
- [@sfdez0](https://github.com/sfdez0)
- [@TaigaSeven](https://github.com/TaigaSeven)
