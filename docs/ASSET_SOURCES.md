# RangHoWorld — 3D asset sources

This catalog records external sources suitable for the Sông Đốc world. Check each pack's current license and preserve its attribution file before importing assets.

## Vehicle packs

- [Kenney Car Kit](https://kenney.nl/assets/car-kit) — CC0; cars and road vehicles; GLTF/FBX/Blend formats. Good for a first traffic and garage variety pass.
- [Kenney Watercraft Kit](https://kenney.nl/assets/watercraft-kit) — CC0; boats and small watercraft for the fishing port and river.
- [Quaternius vehicle collections](https://quaternius.com/) — check the license on each individual pack; useful for cars and transport variety.
- [CC0 Public Domain Models catalog](https://github.com/Papyszoo/CC0-Public-Domain-Models) — large searchable GLB catalog; verify the pack metadata before use.

## Character and environment sources

- [Kenney asset library](https://kenney.nl/assets) — CC0 packs for city props, roads, furniture and vehicles.
- [Poly Haven](https://polyhaven.com/) — CC0 PBR materials, HDRIs and scanned props; useful for realistic surfaces and environment dressing.
- [Quaternius](https://quaternius.com/) — character and environment packs; verify each pack's license and animation/rig compatibility.

## Import and quality rules

1. Prefer GLB/glTF for the current Three.js prototype; keep source files and license metadata in the repository's asset manifest.
2. Do not rip models, textures, characters, audio or maps from GTA V or other commercial games. Aim for a similar level of believable presentation, not copied copyrighted assets.
3. Before an asset enters the game, check its license, polygon count, texture memory, scale, pivot, wheel separation, rig and animation clips.
4. Keep high-detail assets streamed by district/area; use lower-detail LODs and simplified collision meshes on iPhone.
5. Imported assets must replace prototype geometry in gameplay, not just appear in a showcase scene.

## Current implementation status

The current browser build has a procedural Sông Đốc bridge, varied procedural traffic vehicles and NPC clothing palettes. The external packs above are sourcing targets; their original GLB models have **not yet been imported** into the game. The current traffic should not be described as photorealistic or GTA V quality.
