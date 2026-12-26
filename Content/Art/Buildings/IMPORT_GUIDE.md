# RangHoWorld authored building mesh import guide

These OBJ files are editable source meshes. Import them into the Unreal project to create engine Static Mesh assets.

## Cholon shophouse B

1. In Unreal Editor, open the Content Browser and import `Content/Art/Buildings/CholonShophouse_B.obj` (keep `CholonShophouse_B.mtl` beside it during import).
2. Use centimetres / scale 1.0. The authored footprint is approximately 8 m x 18 m, with the street facade facing the negative Y direction.
3. Enable material import if offered, then inspect all imported material slots. The MTL contains slot names and basic colour/roughness hints only; it does not contain texture maps.
4. Create proper Unreal PBR materials for plaster, stone, concrete, trim, glass, metal, sign, fabric and foliage. Use texture sets with base colour, normal, roughness and ambient occlusion as appropriate. Glass needs a separately tuned translucent or suitable opaque-reflection material according to the target renderer.
5. Inspect normals, backface visibility, mesh pivot, collision, LOD/Nanite suitability and draw cost. Add collision appropriate to gameplay; do not use the decorative railing and AC details as complex collision.
6. Assign the imported Static Mesh to `CholonShopMesh` on the RangHoWorldTown actor or class defaults. Rebuild the actor to replace the Cholon placeholder shop blocks.

## Saigon tube house A

Import `SaigonTubeHouse_A.obj` with its adjacent MTL and assign the resulting Static Mesh to `SaigonTubeHouseMesh`.

## Important

OBJ/MTL import is not a finished art pass. The meshes currently have no authored texture maps or production UV validation. Check scale, orientation, material slots, UVs, lighting, collision and performance in the target Unreal Engine version. The repository source changes have not been compiled or visually tested in Unreal Editor.
