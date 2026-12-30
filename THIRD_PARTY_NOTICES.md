# Third-Party Notices

This file records known upstream notices for components and assets used by THE KEYS OF SHADOWS. It supplements, and does not replace, the original [MIT license](LICENSE.md) or the license files shipped with dependencies. The project does not claim ownership of third-party code or art.

## Inherited project and framework

- The codebase is based on [GLCrawler](https://github.com/sfdez0/GLCrawler), an existing GpO/OpenGL course project. Preserve its historical contributor credits, including Sergio Fernández and Dandan Liang as reflected in commit history and sfdez0 and TaigaSeven as named in the inherited README and MIT notice.
- The inherited README credits the [GpO framework](https://github.com/juanpebm/gpo-framework) to Juan Pablo (`juanpebm`).
- The root [LICENSE.md](LICENSE.md) remains unchanged. It identifies its copyright holders and says its grant applies to project source code, not the artistic assets listed below.

## Bundled libraries

Keep each dependency's own license and copyright files with its source.

| Component | Local source | License / notice |
|---|---|---|
| GLFW | `libs/glfw` submodule | zlib-style license in `LICENSE.md`; retain its copyright and conditions. |
| GLM | `libs/glm` submodule | The bundled `copying.txt` offers the MIT or Happy Bunny (modified MIT) license. |
| Assimp | `libs/assimp` submodule | BSD 3-Clause root license and additional notices for included components. Keep the full upstream license file. |
| Dear ImGui | `libs/imgui` submodule | MIT, copyright Omar Cornut; retain `LICENSE.txt`. |
| GLAD | `libs/glad` | BSD 3-Clause, copyright ArrayFire; retain `LICENSE`. |
| A* pathfinding | `libs/astar` | ISC, copyright Damian Barczynski, as stated in `AStar.hpp`. The inherited README incorrectly called this MIT. |
| stb_image | `include/stb/stb_image.h` | The header offers MIT or public-domain terms; its complete notice is included in the header. |

## Game art and models

These credits and license labels were inherited from the project README. Preserve them when source assets are redistributed. The inherited project README records the Sketchfab models as CC BY 4.0. Keep the original asset/download records with any future asset replacement or redistribution; these inherited labels have not been independently re-audited against every model page.

| Asset | Creator / source | License recorded by the inherited project | Use in this snapshot |
|---|---|---|---|
| Castle Brick 02 Red texture | [Poly Haven](https://polyhaven.com/a/castle_brick_02_red), Rob Tuytel | CC0 1.0 | Environment material. |
| Concrete Floor Damaged 01 texture | [Poly Haven](https://polyhaven.com/a/concrete_floor_damaged_01), Rob Tuytel | CC0 1.0 | Environment material. |
| Sand 03 texture | [Poly Haven](https://polyhaven.com/a/sand_03), Charlotte Baglioni | CC0 1.0 | Environment material. |
| Animated Flame sprite | [OpenGameArt](https://opengameart.org/content/animated-flame), dorkster | CC BY-SA 3.0 | Torch flame animation. Keep attribution; share-alike terms apply to adaptations. |
| Bunker Door model | [Sketchfab](https://sketchfab.com/3d-models/bunker-door-153c7436da9b47e59f7539c1c54104f1), Skotchet | CC BY 4.0 (inherited record) | Exit door. |
| Medieval Torch (worn) model | [Sketchfab](https://sketchfab.com/3d-models/medieval-torch-worn-16e59c78217d42c195492089d7f398c5), reddification | CC BY 4.0 (inherited record) | Torch and hanger. |
| Key model | [Sketchfab](https://sketchfab.com/3d-models/key-99ee9ff58fd14cb19309da81d0b098c9), Gektark | CC BY 4.0 (inherited record) | Collectible keys. |
| Cloth Ghost model | [Sketchfab](https://sketchfab.com/3d-models/cloth-ghost-f4fc1cd448c04a809d106975cfa7011b), ANDRE | CC BY 4.0 (inherited record) | Legacy asset remains in `data/enemy`; the ghost is not initialized or spawned by gameplay. |

The inherited project also credits [Online 3D Viewer](https://3dviewer.net/) as a model conversion tool. It is a tool credit, not the source of the model assets above.

## Unused sample meshes omitted from this snapshot

The inherited `data/cat.obj` and `data/suzanne.obj` files had no provenance/license record in the repository and were not referenced by gameplay or tests. They are omitted from this project-history snapshot while their source and licensing remain unverified. Copies remain in the original working project and backup. No license is asserted for them.
