# RangHoWorld — Realism implementation status

This document records what is actually implemented in the Unreal Engine C++ foundation.
It is not a claim of GTA 5 visual or simulation parity.

## Visual quality and storage target

- The previous 2–5 GB install-size target is withdrawn. There is no fixed maximum game size; visual quality and world detail take priority.
- Storage should be spent on licensed high-quality environment, architecture, vehicle, character, animation, audio, and PBR texture assets—not duplicated or unused files.
- Target asset quality: high-detail hero assets and buildings with 2K–4K texture sets where they visibly matter; smaller props use appropriately sized textures and LODs.
- Build a vast original fictionalized Saigon as the primary GTA Việt Nam-inspired world: downtown towers, Chợ Lớn-inspired commercial quarter, tube-house neighborhoods, Thu Duc-style new-city districts, riverside boulevards, bridges, expressways, green spaces, outer suburbs, ports and coastal regions. Do not copy real Saigon block-for-block or reproduce GTA V's exact map or proprietary assets.
- Use physically based materials (base colour, normal, roughness, ambient occlusion; metallic where appropriate), realistic scale, collision, and proper light response.
- Prioritize a high-quality Unreal Engine presentation, but retain scalable mobile settings. Large assets and world areas should stream on demand; use LODs, texture streaming, mesh instancing, and level/World Partition streaming where appropriate.
- iPhone hardware remains a performance limit regardless of install size. Provide device-scaled quality presets and measure frame time, memory, thermal behaviour, and storage use on actual target devices.
- A larger download does not itself improve graphics. The visual upgrade requires replacing blockout geometry and placeholder materials with authored or properly licensed production assets, then lighting and testing the scene.
- This is a target specification, not a claim that the assets or visual quality described below have already been delivered.

## Implemented in source

- Procedural low-relief coastal-delta terrain mesh with configurable grid resolution and height amplitude.
- Terrain height sampling includes broad natural undulation, a raised bank, a shallow canal depression, and a drainage depression.
- A road mesh follows the sampled terrain profile instead of using a flat road slab.
- Two sidewalk meshes are generated beside the road.
- Separate physical-material overrides are assigned to soil, asphalt, and sidewalks.
- Rain intensity can be set through `SetRainIntensity(0..1)`; it interpolates the configured dry/wet friction values.
- Ground, asphalt, and sidewalk material slots are exposed for project-authored PBR materials.
- The old oversized placeholder road slab was removed so it no longer covers the generated road.

## Not yet implemented / not verified

- No production PBR texture set is included or assigned. The exposed material slots still need authored materials with base colour, normal, roughness, ambient occlusion, and suitable tiling.
- Terrain shape is procedural approximation, not a surveyed or GIS-derived RangHo City heightmap.
- No puddle simulation, tire deformation, mud displacement, water flow, or physically based rain accumulation.
- Rain intensity is not yet connected to a complete weather controller.
- The original vehicle implementation had no wheel suspension or tire model; a custom four-point raycast prototype is now documented below. There is still no Chaos Vehicles class, calibrated production tire model, crash deformation, or vehicle handling test.
- The procedural town buildings are still block-based placeholders; this change does not make them photorealistic.
- The Unreal project has not been compiled or opened in Unreal Editor in this environment. Runtime behaviour and API compatibility must be verified in the target Unreal Engine version.

## Editor setup required

1. Open the project with an Unreal Engine version that includes the Procedural Mesh Component plugin.
2. Build the C++ project and fix any engine-version API differences reported by the compiler.
3. Create PBR materials for soil/mud, asphalt, and sidewalk, then assign them to the terrain actor's exposed material properties.
4. Connect the weather system's rain value to `SetRainIntensity`.
5. Test collision, slopes, road seams, wet/dry friction transitions, and mobile performance in a packaged build.

## Performance note

The terrain is one generated mesh section with a configurable grid (default 160 x 160). This is suitable as a foundation, not a final large-world streaming solution. Production terrain should be split into streamed tiles with level-of-detail and collision budgets.

## Police and night-light update

- The town actor now advances its own 24-minute day cycle and toggles the 14 street fixtures on between 18:00 and 06:00.
- Street fixtures are movable point lights with warm color, attenuation and shadow casting.
- The police-car blockout now has four wheel shapes, bumpers, and alternating red/blue emergency point lights.
- The police station/checkpoint and patrol car are still primitive-mesh blockouts, not final licensed vehicle/building assets.
- Police NPC patrol routes, traffic stops, pursuit logic, siren audio, and a real police vehicle model are not implemented.
- These changes have not been compiled or run in Unreal Editor; lighting quality, performance, and visual output remain unverified.

## Browser prototype update — December 2026

- Added a playable delivery-job loop: accept the seafood delivery, collect the order at the fishing-port marker, deliver it to the grocery shop, and receive 20,000đ.
- Delivery progress and completion are stored with the browser save data; older v0.8 save data is still read on migration.
- The browser scene now updates sun position/intensity, ambient lighting, sky colour and fog from its in-game clock to create a visible day/night cycle.
- The moving police traffic vehicle now has alternating red/blue emissive beacons and point-light spill.
- Nearby pedestrians can respond to the interact button with short Vietnamese dialogue.
- Weather option labelled “SƯƠNG” replaces the unrealistic snow option for the RangHo City setting.
- This is browser-prototype functionality. It does not establish that the separate Unreal Engine project has these systems, and it has not been runtime-tested on iPhone or in Unreal Editor.


## World setting change — December 2026

- RangHoWorld's main world is now a vast fictionalized Saigon / Ho Chi Minh City, under the GTA Việt Nam direction. The earlier Sông Đốc and Los Santos settings are retired as primary maps.
- The Unreal terrain footprint is configured to 14 km x 10 km. The Unreal town blockout now lays out connected boulevard and cross-street grids, a downtown tower cluster, a landmark-tower silhouette, a Chợ Lớn-inspired commercial quarter, Thu Duc-style residential superblocks, an elevated expressway, river crossings and pocket parks.
- Existing tube-house rows, market stalls, piers, streetlights and police checkpoint are distributed on the larger city coordinate layout.
- The Unreal blockout still uses primitive cube meshes. This is a district layout/proportion pass, not production art or a photorealistic city. It has not been compiled or tested in Unreal Editor.
- The browser prototype remains a separate older prototype and has not yet been rebuilt to show this Unreal Saigon layout.
- Build original fictionalized districts; do not reproduce real Saigon block-for-block or copy GTA V's exact map, assets, or protected designs.


## Unreal high-fidelity renderer baseline — December 2026

- Enabled the UE5 renderer baseline for Lumen dynamic global illumination and reflections, Virtual Shadow Maps, Nanite project support, Temporal Super Resolution, volumetric fog, virtual textures, and texture streaming through DefaultEngine.ini.
- Added an Epic scalability profile as the desktop visual target. This is a renderer configuration baseline only; actual frame rate depends on the GPU, scene complexity, asset budgets, and engine version.
- Corrected malformed escaped newline characters in RangHoWorldSky.cpp so the day/night light intensity statements are separate C++ statements.
- No production vehicle, character, building, road, foliage, decal, or interior asset packs have been imported by this change. Existing town geometry remains blockout geometry until replaced with authored/licensed production assets.
- No Unreal Editor compile, shader compile, packaged build, or visual runtime test was available here. Verify renderer settings and build compatibility in the installed Unreal Engine version before treating this baseline as validated.


## Authored Saigon tube-house mesh integration — December 2026

- Added an editor-assignable production mesh slot for the authored OBJ at Content/Art/Buildings/SaigonTubeHouse_A.obj.
- When the imported mesh is assigned, the town generator places that mesh for each tube-house instance and skips the procedural cube facade. The procedural facade remains as a fallback when the property is unset.
- The repository OBJ/MTL is source geometry, not yet an Unreal .uasset. Import it through the Unreal Editor (Content Browser > Import), inspect its material slots and collision, then assign the resulting Static Mesh to SaigonTubeHouseMesh on the town actor / class defaults.
- This is one authored building family only; it does not yet replace towers, shops, roads, vehicles, foliage, NPCs, or interiors. Repeated placement uses one mesh and therefore needs material variation and instancing/streaming work for production scale.
- The added facade-detail fallback is still blockout geometry and is not equivalent to a high-end authored model.

## Authored environment mesh pipeline — December 2026

- Added editor-assignable Static Mesh slots for downtown tower, Cholon shop-house, and street-tree production assets alongside the existing Saigon tube-house slot.
- When assigned, the town generator uses the authored tower/shop/tree mesh and skips the corresponding primitive blockout for those instances.
- Improved the unassigned tree fallback from cube primitives to cylinder trunks and sphere canopies. This is still placeholder foliage, not photorealistic vegetation.
- The downtown tower and Cholon shop fallbacks remain blockout geometry until production meshes are imported and assigned.
- The new mesh slots do not create or include the production assets themselves. Import licensed/original meshes in Unreal Editor and assign them on the RangHoWorldTown actor or class defaults.
- This source change has not been compiled or visually tested in Unreal Editor. Verify mesh scale, pivot, collision, material slots, Nanite settings, and performance in the target engine version.



## Cholon shophouse authored mesh pass — December 2026

- Added `Content/Art/Buildings/CholonShophouse_B.obj` and its MTL source as a second original Vietnamese-inspired commercial building family.
- The mesh contains a three-level street facade, recessed shopfront glazing, upper windows, two projecting balconies with railings, pilasters, belt courses, signboard, striped awning, roller shutter slats, rooftop parapet, utility room, AC condenser details, and planter silhouettes.
- The existing `CholonShopMesh` editor property is the intended assignment slot. Import the OBJ as a Static Mesh and assign it to that property to replace the Cholon cube blockouts.
- The OBJ/MTL are authored source geometry and material-slot hints, not finished photorealistic assets. No texture maps or UV layout are supplied; create/assign proper Unreal PBR materials, verify normals and collision, and add material/colour variation before production use.
- Geometry scale is authored in centimetres (approximately 8 m wide, 18 m deep, and 15 m to the roof slab). Check the import scale and front-facing orientation in Unreal Editor.
- This asset has not been imported, compiled, or visually tested in Unreal Editor here. The Cholon district remains blockout until the mesh is imported and assigned.


## Authored tower, foliage and district scale pass — December 2026

- Added `Content/Art/Buildings/SaigonOfficeTower_A.obj` with separate glass, metal, concrete and shadow material slots. The authored source includes a podium, curtain-wall envelope, repeated floor spandrels/mullions, entrance portal, roof penthouse and cooling equipment.
- Added `Content/Art/Foliage/SaigonStreetTree_A.obj` with a tapered trunk, branches and layered broadleaf crown. This is a stylized authored mesh, not a photoreal scanned tree or a production wind-enabled foliage asset.
- Corrected the authored downtown tower height scale to use the tower mesh's approximately 12,200 cm source height.
- Corrected tube-house placement from an accidental 100x coordinate multiplication so the 32-house cluster sits within a realistic neighborhood footprint on the 14 km x 10 km map.
- Reworked the Cholon commercial cluster to a dense 8-by-3 layout and adjusted authored/fallback shop dimensions and height scaling to match the architectural source mesh.
- The existing editor properties `SaigonTowerMesh`, `StreetTreeMesh`, `CholonShopMesh`, and `SaigonTubeHouseMesh` are the assignment points. Import the OBJ assets and assign them in Unreal Editor; source OBJ files do not automatically become Unreal Static Mesh assets.
- OBJ/MTL files provide geometry and material-slot hints only. Production PBR textures, UV review, glass tuning, tree wind/leaf-card work, collision review, LODs, instancing and visual polish remain outstanding.
- Source has not been compiled or opened in Unreal Editor. Scale corrections are code-level changes and still require visual confirmation in the target engine version.


## Asset-source validation automation — December 2026

- Added `tools/validate_obj_assets.py` to check that each authored OBJ has vertices/faces, positive in-range face indices, a present MTL library, and no undefined `usemtl` slots.
- Added GitHub Actions workflow `.github/workflows/validate-assets.yml` to run that structural validation when OBJ/MTL assets or the validator change.
- This checks source-file structure only. It does not validate Unreal import results, UV quality, normals, collision, materials, lighting, runtime performance, or visual fidelity.


## Original patrol sedan source mesh — December 2026

- Added `Content/Art/Vehicles/SaigonPatrolSedan_A.obj` and its MTL definitions as an original fictional patrol sedan source mesh. The geometry includes a sedan body, hood/trunk, cabin glazing, front/rear bumpers, grille, lamps, four tyres with wheel/rim/hub geometry, side stripe and roof emergency lightbar.
- Added the editor-assignable `PoliceVehicleMesh` slot to `ARangHoWorldTown`. When an imported Static Mesh is assigned, the police-car primitive blockout is skipped; the existing red/blue flashing point lights remain separate from the vehicle mesh. When unset, the previous blockout remains as fallback.
- The OBJ is source geometry only (approximately 4.9 m long); it is not a photoreal or drivable vehicle. It has no UV texture set, cabin interior, rig, animated wheels, steering, suspension, Chaos physics, siren audio, or damage system.
- Import the OBJ/MTL in Unreal Editor, review its material slots, pivot, normals and collision, assign production PBR materials, then set `PoliceVehicleMesh` on the town actor. No Unreal import, compile, or runtime test was available in this environment.


## Drivable vehicle and enter/exit interaction — December 2026

- Added `ARangHoWorldVehicle`, a physics-simulated Pawn with a follow camera, throttle/reverse forces, speed-limited forward/reverse drive, yaw steering torque, and a brake input. It uses a simple single-body arcade handling model; it is not a Chaos Vehicles wheel/suspension simulation.
- The GameMode now spawns a parked starter vehicle near the central world origin and exposes `StarterVehicleClass` so a GameMode Blueprint can spawn an authored vehicle Blueprint. The player character can trace for a vehicle in front of the camera and possess it with **E**. Vehicle controls: **W/S** throttle and reverse, **A/D** steering, **Space** brake, **E** exit to a newly spawned on-foot character.
- Added an optional `VehicleVisualMesh` property so the imported patrol sedan mesh can be assigned to the physics body. The primitive cube body remains the fallback when no imported mesh is assigned.
- No Unreal Editor compile, packaged build, input test, physics test, or visual runtime test was possible here. Confirm the starter-car spawn location relative to the level's PlayerStart and ground collision, and validate the imported mesh's collision/pivot before playtesting.


## Four-wheel suspension and tire handling prototype — December 2026

- Reworked `ARangHoWorldVehicle` from a single-body force/torque arcade mover into a custom four-contact-point raycast vehicle prototype.
- Each wheel independently traces the ground and applies spring force plus velocity damping at its suspension mount. Adjustable rest length, travel, spring strength and damper strength are exposed as tuning properties.
- Added four non-colliding wheel visuals. Their positions follow each ground hit, front wheels steer, and wheel rotation advances from contact-point longitudinal speed.
- Added contact-plane tire forces: rear axle propulsion/reverse, lateral grip, traction limits and service-brake friction. Drive/reverse speeds and tire grip are tunable.
- This is custom raycast suspension and tire-force code, not Unreal's Chaos Vehicles plugin. It does not yet include a calibrated Pacejka tire model, differential, gears, drivetrain torque curve, ABS, traction control, anti-roll bars, wheel collision, suspension travel validation, or damage deformation.
- The body still needs a suitable simple convex collision shape. The imported patrol sedan mesh must be reviewed for pivot, dimensions, and physics collision before assignment; do not assume its detailed render mesh is a safe physics collider.
- No Unreal Editor compile, physics simulation, packaged build, or handling test was run here. Spring/damper values, ground trace channel, wheel orientation and chassis stability must be tuned in the target UE version.
