# THE KEYS OF SHADOWS

**THE KEYS OF SHADOWS** is a 3D first-person maze adventure game developed using C++17, OpenGL, and CMake.

Explore mysterious maze environments, discover hidden keys, unlock doors, and find the portal to complete each level.

## Gameplay

- Explore three different maze environments.
- Find three hidden keys in each map.
- Unlock doors and discover new paths.
- Find the exit portal to complete a level.
- Navigate through obstacles and explore the environment.

## Features

- 3D first-person exploration.
- Main Menu with New Game, Continue, and Level Selection.
- Multiple maze environments.
- Key collection and door unlocking.
- Portal-based level progression.
- Player movement and collision detection.
- Lighting, textures, and particle effects.
- Minimap and in-game HUD.
- Pause menu and game settings.
- Save and load game progress.
- Victory and game-over screens.

## Graphics Concepts

The project demonstrates the following Computer Graphics concepts:

- OpenGL primitive rendering: `GL_POINTS`, `GL_LINES`, `GL_LINE_LOOP`, `GL_LINE_STRIP`, `GL_TRIANGLES`, `GL_TRIANGLE_FAN`, and `GL_TRIANGLE_STRIP`.
- 2D shapes and circle drawing.
- 2D transformations: translation, rotation, and scaling.
- 3D objects and geometric shapes, including spheres.
- 3D transformations: translation, rotation, and scaling.
- Lighting and shading.
- Texture mapping.
- Particle effects.

## How to Play

1. Start a new game or continue an existing game.
2. Choose a maze level.
3. Explore the environment and search for hidden keys.
4. Collect all required keys to unlock the exit.
5. Find the portal and complete the level.

For movement and interaction controls, check the **Instructions** option in the game menu.

## Screenshots

Add gameplay screenshots to the `screenshots` folder.

### Main Menu
![Main Menu](screenshots/main-menu.png)

### Gameplay
![Gameplay](screenshots/gameplay.png)

### Key Collection
![Key Collection](screenshots/key-collection.png)

### Exit Portal
![Exit Portal](screenshots/portal-or-victory.png)

## Build and Run

### Requirements

- Windows
- C++17 compatible compiler
- CMake
- OpenGL-compatible graphics driver

### Build Instructions

Open PowerShell in the project root directory and run:

```powershell
git submodule update --init --recursive
cmake -S . -B build
cmake --build build --config Release --target gpo_proyecto_final
Set-Location build
.\bin\Release\gpo_proyecto_final.exe
```

Run the executable from the `build` directory so the game can access its required resources.

### Run Tests

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target game_logic_tests
ctest --test-dir build -C Release --output-on-failure
```
