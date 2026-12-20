# RangHoWorld — 3D asset sources

This catalog records external sources suitable for the Sông Đốc world. Check each pack's current license and preserve its attribution file before importing assets.

## Vehicle packs

- [Kenney Car Kit](https://kenney.nl/assets/car-kit) — CC0; cars and road vehicles; GLTF/FBX/Blend formats. Good for a first traffic and garage variety pass.
- [Kenney Watercraft Kit](https://kenney.nl/assets/watercraft-kit) — CC0; boats and small watercraft for the fishing port and river.
- [Quaternius vehicle collections](https://quaternius.com/) — check the license on each individual pack; useful for cars and transport variety.
- [CC0 Public Domain Models catalog](https://github.com/Papyszoo/CC0-Public-Domain-Models) — large searchable GLB catalog; verify the pack metadata before use.

## Character and environment sources

- [Vinish.dev rigged people](https://vinish.dev/free-3d-models/people) — eight rigged GLB people with textured clothes and Idle/Walk/Run clips (casual man/woman, business man/woman, construction worker, doctor, soldier, runner). CC BY 4.0; include the creator credit in the game credits.
- [Vinish.dev character animation library](https://vinish.dev/free-3d-models/character-animations) — rigged man/woman with 36 clips. CC BY 4.0.
- [Mint realistic character library](https://mint.gg/free-3d-models/realistic-male-character) — static realistic character GLBs under CC0; useful as background extras, not animated NPCs.

- [Kenney asset library](https://kenney.nl/assets) — CC0 packs for city props, roads, furniture and vehicles.
- [Poly Haven](https://polyhaven.com/) — CC0 PBR materials, HDRIs and scanned props; useful for realistic surfaces and environment dressing.
- [Quaternius](https://quaternius.com/) — character and environment packs; verify each pack's license and animation/rig compatibility.

## High-quality ground and road PBR materials (CC0)

Use these scanned PBR sets for the Sông Đốc terrain and streets. Import the 2K set for mobile and 4K for desktop; bring in Albedo/Base Color, Normal (DirectX for Unreal), Roughness, Ambient Occlusion and optional Displacement. Build Unreal Material assets with tiled UVs and puddle/wetness variation for the rainy coastal climate.

- [Asphalt 01 — worn, dirty road aggregate](https://polyhaven.com/a/asphalt_01) — CC0; asphalt road surface.
- [Asphalt 04 — cracked weathered road](https://polyhaven.com/a/asphalt_04) — CC0; older patched roads and alley edges.
- [Dirt — compacted soil and grit](https://polyhaven.com/a/dirt) — CC0; unpaved lots and road shoulders.
- [Dirt Floor — uneven muddy soil](https://polyhaven.com/a/dirt_floor) — CC0; muddy yards and waterside paths.
- [Rocks Ground 08 — damp mud and gravel](https://polyhaven.com/a/rocks_ground_08) — CC0; wet ground around docks and canals.

The Unreal town actor exposes separate editable material slots for Ground, Asphalt, Sidewalk and Wet Mud. The material assets themselves still need to be imported and assigned in the Unreal Editor; the source textures are not yet bundled in this repository.

## Import and quality rules

1. Prefer GLB/glTF for the current Three.js prototype; keep source files and license metadata in the repository's asset manifest.
2. Do not rip models, textures, characters, audio or maps from GTA V or other commercial games. Aim for a similar level of believable presentation, not copied copyrighted assets.
3. Before an asset enters the game, check its license, polygon count, texture memory, scale, pivot, wheel separation, rig and animation clips.
4. Keep high-detail assets streamed by district/area; use lower-detail LODs and simplified collision meshes on iPhone.
5. Imported assets must replace prototype geometry in gameplay, not just appear in a showcase scene.

## Current implementation status

The browser build now loads actual GLB vehicle models from the Kenney Car Kit CC0 collection (sedan, pickup/truck, SUV, taxi, police and ambulance variants) and seven rigged, textured, clothed human models from Vinish.dev. Pedestrian models include Idle/Walk/Run clips; the game uses the Walk clip for moving pedestrians and Idle for seated drivers/shop NPCs. Assets are fetched from their published HTTPS sources and cached per model at runtime. The current game is still not photorealistic or GTA V quality: the vehicle set is stylized, and NPC clothing/body variety is limited to the included pack. More realistic motorcycles, boats, local Vietnamese clothing, facial variation and animation blending remain to be integrated.

## Required credits

- Vehicles: Kenney, Car Kit, CC0 1.0 (credit appreciated, not required): https://kenney.nl/assets/car-kit
- Human models: vinish.dev, Rigged People, CC BY 4.0: https://vinish.dev/free-3d-models/people

