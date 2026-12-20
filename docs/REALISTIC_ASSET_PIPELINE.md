# RangHoWorld realistic asset pipeline

## First authored mesh
- `Content/Art/Buildings/SaigonTubeHouse_A.obj` — multi-part Saigon tube-house/shophouse mesh in centimeters, with shopfront glazing and shutter, upper windows, balcony slabs and railings, awning, signboard, roof parapet, rooftop water tank, AC compressors, duct and drainpipes.
- `Content/Art/Buildings/SaigonTubeHouse_A.mtl` — material slots for plaster, concrete, dark glazing, metal, wood, awning and roof.

## Import into Unreal Engine 5
1. Enable the Interchange Importer / OBJ translator if OBJ import is unavailable in the Content Browser.
2. Import the OBJ and keep its material slots. Import the MTL alongside it.
3. Replace procedural tube-house blockout references with this Static Mesh; create proper collision and use Nanite only where supported by the target platform.
4. Replace flat MTL colors with authored 2K/4K PBR material sets (Base Color, Normal, Roughness, Ambient Occlusion), weathering and decals.

## Honest status
This is the first authored architectural mesh, not a photoreal finished asset. It has not been imported or tested in Unreal Editor. The current town generator still contains primitive blockout pieces; replace those with imported production meshes rather than adding more cubes. Do not describe the game as photoreal/4K until assets are imported, lit, profiled and visually verified on target hardware.
