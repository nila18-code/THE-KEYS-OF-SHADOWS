# THE KEYS OF SHADOWS

**A First-Person 3D Dungeon Adventure Game**

THE KEYS OF SHADOWS is a 3D first-person dungeon adventure game developed using **C++17, OpenGL, and CMake** as a Computer Graphics and Animation course project.

Explore mysterious dungeon mazes, discover hidden keys, and unlock the exit portal. Choose from three different maze maps and experience an adventure built around exploration and discovery.

## Game Features

- First-person 3D dungeon exploration
- Three different maze maps
- Key collection system
- Locked exit portal
- Main menu and level selection
- Continue previously saved gameplay
- Adjustable game settings
- In-game instructions and controls
- 3D models, textures, lighting, and graphical effects

## Screenshots

### Main Menu
![Main Menu](screenshots/Main%20Menu.PNG)

### Gameplay
![Gameplay](screenshots/gameplay.PNG)

### Key
![Key](screenshots/key.PNG)

### Key Collection
![Key Collection](screenshots/key-collection.png)

### Exit Portal
![Exit Portal](screenshots/exit-portal.PNG)

### Level Selection
![Level Selection](screenshots/level-selection.PNG)

### Settings
![Settings](screenshots/settings.PNG)

### Instructions / How to Play
![Instructions](screenshots/instructions.PNG)

## Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Core game development |
| OpenGL | 3D graphics rendering |
| CMake | Build configuration |
| GLFW | Window and input management |
| GLM | Mathematics for graphics |
| GLAD | OpenGL function loading |
| Assimp | 3D model importing |
| Dear ImGui | Graphical user interface |

## Development Environment

- Visual Studio Code
- C++17 compatible compiler
- CMake
- Git

## Getting Started

Follow these steps to download, build, and run the project.

### Prerequisites

Make sure you have installed:

- Git
- CMake
- A C++17 compatible compiler
- An OpenGL-compatible graphics system

### 1. Clone the Repository

Clone the repository with its required Git submodules:

```bash
git clone --recurse-submodules https://github.com/nila18-code/THE-KEYS-OF-SHADOWS.git
```

Move into the project directory:

```bash
cd THE-KEYS-OF-SHADOWS
```

### 2. Configure the Project

```bash
cmake -S . -B build
```

### 3. Build the Project

For a Release build:

```bash
cmake --build build --config Release
```

### 4. Run the Game

On Windows, run:

```powershell
.\build\bin\Release\gpo_proyecto_final.exe
```

**Note:** Run the executable from the project root directory so that the game can locate its resource files correctly.

## Project Structure

```text
THE-KEYS-OF-SHADOWS/
│
├── data/                   # Game assets and resources
├── include/                # Header files
├── libs/                   # External libraries (Git submodules)
├── screenshots/            # Game screenshots
├── src/                    # C++ source files
├── tests/                  # Test files
│
├── CMakeLists.txt          # CMake build configuration
├── .gitmodules             # Git submodule configuration
├── .gitignore              # Git ignore rules
├── README.md               # Project documentation
├── SOURCE_ACKNOWLEDGEMENT.md
└── THIRD_PARTY_NOTICES.md
```

## Controls

The game includes first-person movement and in-game interaction.

For the complete control instructions, launch the game and select **Instructions / How to Play** from the main menu.

## Acknowledgement

This project is based partly on **GLCrawler**, with modifications and extensions developed to create THE KEYS OF SHADOWS.

Third-party libraries and asset acknowledgements are documented in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Additional source information is available in [SOURCE_ACKNOWLEDGEMENT.md](SOURCE_ACKNOWLEDGEMENT.md).

## Author

Developed as a **Computer Graphics and Animation** course project.

**GitHub:** [nila18-code](https://github.com/nila18-code)

---

*Explore the dungeon. Find the keys. Unlock the shadows.*
