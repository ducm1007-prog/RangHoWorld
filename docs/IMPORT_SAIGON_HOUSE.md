# Import the authored Saigon tube-house mesh

This repository includes source geometry at:

- `Content/Art/Buildings/SaigonTubeHouse_A.obj`
- `Content/Art/Buildings/SaigonTubeHouse_A.mtl`

The OBJ/MTL files are source assets. Unreal must import them into Static Mesh assets before the C++ town generator can use them.

## Unreal Editor steps

1. Open the RangHoWorld project in Unreal Editor.
2. In the Content Browser, create or open `Content/Art/Buildings`.
3. Choose **Import** and select `SaigonTubeHouse_A.obj`. Keep the MTL beside the OBJ so the importer can read its material groups.
4. In the import dialog, import as a Static Mesh. Review the generated material slots and enable collision generation; inspect the result before accepting.
5. Open the Blueprint/class defaults for `RangHoWorldTown` (or select the spawned town actor in the level).
6. In **Town > Production Meshes**, assign the imported Static Mesh to **SaigonTubeHouseMesh**.
7. Rebuild the town actor in the editor. When the property is assigned, the generator uses this authored mesh for tube-house placements instead of its procedural cube facade fallback.

## Current limits

- This is one authored building family, not a complete city asset library.
- The imported mesh uses a provisional placement scale of 0.65. Adjust after checking the import dimensions in Unreal.
- Review orientation, pivots, material slots, collision, UVs, and texture assignments in the editor.
- The mesh source does not include a finished PBR texture set. Create/assign proper base-colour, normal, roughness, and ambient-occlusion textures/materials for final quality.
- The project has not been compiled or visually tested in Unreal Editor in this environment.
