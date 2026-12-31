# Project Provenance

## Project identity

THE KEYS OF SHADOWS is an individual Computer Graphics course project developed from an inherited C++/OpenGL dungeon-crawler codebase. The project title and current game presentation do not change the origin of the code, art, or models described below.

## Inherited work

The starting project was GLCrawler/GpO, published at <https://github.com/sfdez0/GLCrawler>. Its existing source, maps, graphics modules, and build structure are reused here. The upstream repository history contains work by Sergio Fernández and Dandan Liang; its README also credits sfdez0 and TaigaSeven. The GpO framework is credited there to Juan Pablo (juanpebm). The root `LICENSE.md` retains its original `sfdez0 and TaigaSeven` copyright notice. These credits are preserved and are not claims of authorship by the individual student.

## Student-directed and AI-assisted work

Project direction, requirements, and design decisions are provided by Kamrun Nahar Nila. Codex has assisted with implementation, refactoring, documentation, and verification. This project therefore does not claim that all current code was written manually by the student, or that inherited code and third-party assets are original student work.

Changes made after the reviewed GLCrawler snapshot include:

- Main menu, settings, instructions, level selection, pause/end screens, save/continue flow, English player-facing text, and removal of the chasing ghost from active gameplay.
- Visible OpenGL primitive demonstrations in the exit portal and explicit 2D minimap marker transforms.
- Texture-size handling and English runtime diagnostics.
- Separate level catalog, game-screen flow, save repository, frontend UI, and objective-feedback modules, with focused game-logic tests.
- Project-specific documentation, third-party notices, and local generated-file ignore rules.

These contributions are student-directed and AI-assisted. Git dates on this branch record the actual migration and change times; inherited source dates and contributor history are not rewritten or represented as recent work.

## Asset provenance still under review

The inherited `data/cat.obj` and `data/suzanne.obj` sample meshes are present in this snapshot but are not referenced by runtime or test code. No source or license record for them was found in the project, so their licensing remains unverified. No license is asserted for them; obtain the original source records before redistributing those meshes.
