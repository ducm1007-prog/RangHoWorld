# RangHoWorld authored building mesh import guide

These OBJ files are editable source meshes. Import them into the Unreal project to create engine Static Mesh assets.

## Cholon shophouse B

The current town generator places this mesh in a dense 8-by-3 commercial cluster when `CholonShopMesh` is assigned. The authored source is about 8 m wide, 18 m deep and 17.2 m to the highest rooftop detail; the generator scales its height to the selected shop height.

1. In Unreal Editor, open the Content Browser and import `Content/Art/Buildings/CholonShophouse_B.obj` (keep `CholonShophouse_B.mtl` beside it during import).
2. Use centimetres / scale 1.0. The authored footprint is approximately 8 m x 18 m, with the street facade facing the negative Y direction.
3. Enable material import if offered, then inspect all imported material slots. The MTL contains slot names and basic colour/roughness hints only; it does not contain texture maps.
4. Create proper Unreal PBR materials for plaster, stone, concrete, trim, glass, metal, sign, fabric and foliage. Use texture sets with base colour, normal, roughness and ambient occlusion as appropriate. Glass needs a separately tuned translucent or suitable opaque-reflection material according to the target renderer.
5. Inspect normals, backface visibility, mesh pivot, collision, LOD/Nanite suitability and draw cost. Add collision appropriate to gameplay; do not use the decorative railing and AC details as complex collision.
6. Assign the imported Static Mesh to `CholonShopMesh` on the RangHoWorldTown actor or class defaults. Rebuild the actor to replace the Cholon placeholder shop blocks.

## Saigon office tower A

1. Import `SaigonOfficeTower_A.obj` with the adjacent MTL.
2. The authored tower is approximately 42 m wide, 32 m deep and 122 m tall, including rooftop equipment. The downtown generator scales its height to the district tower height.
3. Assign the imported Static Mesh to `SaigonTowerMesh` on the RangHoWorldTown actor or class defaults.
4. Create/assign PBR glass, metal and concrete materials. Validate glazing reflection, roughness, UVs, collision and Nanite/LOD settings.

## Saigon street tree A

1. Import `Content/Art/Foliage/SaigonStreetTree_A.obj` with its MTL.
2. The authored broadleaf tree is about 13 m tall. Assign the Static Mesh to `StreetTreeMesh` on RangHoWorldTown.
3. Create bark and foliage materials. For production foliage, add leaf cards or Nanite foliage geometry with two-sided shading, wind animation, distance culling and several silhouette variants. The current mesh is a stylized low-poly crown, not photoreal foliage.

## Saigon tube house A

Import `SaigonTubeHouse_A.obj` with its adjacent MTL and assign the resulting Static Mesh to `SaigonTubeHouseMesh`.

## Important

OBJ/MTL import is not a finished art pass. The meshes currently have no authored texture maps or production UV validation. Check scale, orientation, material slots, UVs, lighting, collision and performance in the target Unreal Engine version. The repository source changes have not been compiled or visually tested in Unreal Editor.


## Patrol sedan source mesh

1. Import `Content/Art/Vehicles/SaigonPatrolSedan_A.obj` into `Content/Art/Vehicles` as a Static Mesh and keep the companion `.mtl` beside the OBJ during import.
2. The original fictional patrol sedan is authored in centimetres, approximately 4.88 m long, 2.0 m wide including wheels, and 1.5 m tall including the emergency lightbar. Its origin is at ground centre; the vehicle length runs along X and width along Y.
3. Review material slots (PoliceWhite, PoliceBlue, Glass, DarkTrim, Rubber, WheelMetal, Lamp, RedLens, BlueLens, Plate), assign Unreal PBR materials, and inspect normals, wheel orientation, collision, and pivot.
4. Assign the imported Static Mesh to `PoliceVehicleMesh` on the RangHoWorldTown actor or class defaults. The patrol-car primitive blockout is skipped when this property is assigned; the existing alternating red/blue point lights remain as separate light effects.
5. The mesh is a source-geometry prototype, not a photoreal vehicle or a drivable Chaos vehicle. It has no UV texture set, interior, skeletal rig, suspension, steering, wheel animation, siren audio, or damage system.


## Drivable vehicle prototype

- The Unreal source now includes `ARangHoWorldVehicle`, a single-player arcade-physics Pawn. The GameMode spawns one parked starter vehicle near the central spawn area.
- Walk close to the vehicle, aim at its body and press **E** to enter. Use **W/S** for throttle/reverse, **A/D** to steer, **Space** to brake, and **E** to exit.
- To use the authored patrol sedan as the drivable body, import `Content/Art/Vehicles/SaigonPatrolSedan_A.obj` as a Static Mesh, inspect its simple collision and pivot, then create a Blueprint subclass of `ARangHoWorldVehicle`, assign it to `VehicleVisualMesh`, and give it a simple physics collision body. Then create a Blueprint subclass of `ARangHoWorldGameMode` and set its `StarterVehicleClass` to that vehicle Blueprint so the GameMode spawns it.
- The pawn currently uses a single rigid body and arcade force/torque steering. It is a playable prototype foundation, not a full Chaos wheeled-vehicle setup: there is no independent wheel suspension, tyre friction model, steering linkage, wheel animation, drivetrain/gears, damage, or production vehicle interior. Imported mesh and Unreal runtime behavior still require Editor testing.


## Four-wheel vehicle physics prototype

The drivable Pawn now uses four independent ground raycasts for spring/damper suspension and tire contact forces. Four visual wheel components follow the ground, the front pair steer, and wheel spin follows contact-point speed. Tune the exposed suspension, tire-grip, brake-grip and steering properties on the vehicle Blueprint. This is a custom raycast implementation, not the Chaos Vehicles plugin or a validated production tire model.

For a custom sedan Blueprint, use a simple convex chassis collision shape suitable for simulation, confirm that the mesh pivot is at the chassis centre and that its forward axis is +X, and keep wheel visuals separate from the chassis collision. The current source sedan is static OBJ geometry; inspect it in Unreal Editor before using it as a physics body. Runtime suspension and collision behavior have not been tested here.
