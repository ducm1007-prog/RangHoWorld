# RANGHO WORLD — Prototype 0.1

Bản prototype chơi đơn 3D chạy trên trình duyệt, ưu tiên iPhone Safari ở chế độ ngang.

## Có trong bản thử nghiệm
- Môi trường 3D thành phố thế giới mở nguyên bản, lấy cảm hứng từ quy mô và sự đa dạng đô thị của game sandbox hiện đại: downtown, ngoại ô, đường phố, bờ sông, cảng và cao tốc.
- Nhân vật góc nhìn thứ ba; chuyển sang góc nhìn thứ nhất.
- Joystick cảm ứng, chạy, nhảy, xoay camera bằng cách kéo nền.
- Xe máy mẫu có thể lên/xuống và lái.
- Chu kỳ ngày/đêm và chuyển đổi nắng/nhiều mây/mưa.
- Điều khiển bàn phím WASD, Shift, Space khi thử trên máy tính.

## Chạy thử
Do trình duyệt có thể chặn ES modules khi mở file trực tiếp bằng `file://`, hãy chạy qua máy chủ web cục bộ:

```bash
python3 -m http.server 8000
```

Mở `http://localhost:8000` (đặt `index.html` trong thư mục đang phục vụ).

## Đưa lên HTTPS
Tải toàn bộ thư mục lên dịch vụ hosting tĩnh có HTTPS (ví dụ GitHub Pages, Cloudflare Pages hoặc Netlify). Không cần cài ứng dụng; mở URL HTTPS bằng Safari.

## Lưu ý phạm vi
Đây là prototype nền tảng, chưa phải bản đồ địa lý chính xác hay game hoàn chỉnh. Tài sản 3D đang được dựng thủ tục để kiểm chứng điều khiển và hiệu năng. Chưa có lưu tiến trình bền vững, kinh tế/nhà cửa, âm thanh, va chạm nâng cao hoặc multiplayer. Multiplayer cần máy chủ riêng và đồng bộ trạng thái thực tế ở giai đoạn sau.


## Unreal Engine foundation (experimental)

The repository also contains an experimental Unreal Engine C++ foundation under `Source/RangHoWorld`.
It now includes a procedural delta-terrain mesh, road and sidewalk meshes, and dry/wet surface-friction parameters. This is separate from the browser prototype described above.

**Important:** the Unreal project has not yet been compiled or tested in Unreal Editor. The terrain currently uses placeholder/default materials unless PBR materials are assigned in the editor. The town buildings remain procedural block placeholders. See [the realism implementation status](docs/REALISM_IMPLEMENTATION_STATUS.md) for the exact implemented scope and remaining work.


## Gameplay additions in the browser prototype

- **Home interior:** press TƯƠNG TÁC near the blue house marked NHA CUA TOI to enter the furnished room; press TƯƠNG TÁC again to leave.
- **Delivery job:** open NHIỆM VỤ, accept the seafood delivery, collect it at BẾN CẢNG CÁ, then deliver it to TẠP HOÁ RANGHO CITY for 20,000đ. The destination is marked on the minimap and progress is saved locally.
- **People:** approach a pedestrian and press TƯƠNG TÁC for short Vietnamese dialogue.
- **Day/night:** the sun, sky, fog and 14 streetlights respond to the in-game clock and selected weather.
- **Police traffic:** a moving patrol vehicle has alternating red/blue emergency beacons.

These features are part of the browser prototype in index.html; they are not evidence of a finished Unreal build. They have passed a JavaScript module syntax check, but have not been play-tested in a browser or on iPhone.

## Publish the browser prototype

A GitHub Actions workflow is included at `.github/workflows/pages.yml`. To publish it, open the repository Settings → Pages and set the build/deployment source to **GitHub Actions**. The workflow then deploys the static prototype whenever the main branch receives a change to the game or its documentation. The public play URL should only be shared after the first deployment succeeds.


## New world direction — December 2026

RangHoWorld's primary setting is now a vast fictionalized Saigon / Ho Chi Minh City, as the main GTA Việt Nam-inspired world. Planned connected regions include a dense downtown skyline, Chợ Lớn-inspired commercial streets, Thu Duc-style new-city districts, tube-house neighborhoods, riverside boulevards, bridges, expressways, ports, suburbs, green spaces, and outer coastal regions. The map is designed as an original fictional city, not an exact copy of real-world Saigon or any copyrighted GTA map.

The Unreal C++ blockout has been expanded with district layouts and a 14 km x 10 km terrain footprint. This is still a procedural greybox: buildings, roads, parks and landmarks use primitive meshes. It is not photorealistic, has not been compiled or tested in Unreal Editor, and is not yet the playable browser build. Production-quality licensed meshes, 2K–4K PBR materials, authored interiors, vehicle assets, streaming tiles, lighting passes and device profiling remain necessary.


## Authored Unreal environment source meshes

Original OBJ/MTL source assets now include:
- `Content/Art/Buildings/SaigonTubeHouse_A.obj` — narrow Saigon tube-house facade.
- `Content/Art/Buildings/CholonShophouse_B.obj` — detailed three-level Cholon commercial shophouse.
- `Content/Art/Buildings/SaigonOfficeTower_A.obj` — curtain-wall office tower with podium and rooftop plant.
- `Content/Art/Foliage/SaigonStreetTree_A.obj` — stylized tropical broadleaf street tree.

Import these into Unreal Editor as Static Mesh assets and assign them to the corresponding mesh properties on `ARangHoWorldTown`. Follow [the import guide](Content/Art/Buildings/IMPORT_GUIDE.md). OBJ/MTL files are source geometry and material-slot hints, not completed photoreal assets: texture maps, UV validation, material authoring, collision, LOD/instancing and visual tests remain required. The latest source pass also corrected tube-house cluster placement and authored tower/shop scaling; verify these changes in Unreal Editor before treating the world layout as final.


The authored OBJ/MTL sources have a structural validator at `tools/validate_obj_assets.py`, automatically run by the GitHub Actions workflow `.github/workflows/validate-assets.yml` when art source files change. A passing result only verifies file structure and material-slot references; it is not an Unreal build or visual quality test.


### Unreal vehicle prototype
- Added a physics-driven single-player vehicle Pawn with enter/exit interaction and keyboard controls. See `docs/REALISM_IMPLEMENTATION_STATUS.md` and `Content/Art/Buildings/IMPORT_GUIDE.md` for current limitations and setup.

To use the authored sedan as the spawned car, create a Blueprint subclass of `ARangHoWorldVehicle`, set `VehicleVisualMesh`, then set `StarterVehicleClass` on a Blueprint subclass of `ARangHoWorldGameMode`.


### Vehicle simulation prototype
The Unreal C++ vehicle now has four independent raycast suspension points, spring/damper forces, tire grip and braking forces, front-wheel steering, and speed-driven wheel visuals. It remains an uncompiled custom physics prototype, not a finished Chaos Vehicles implementation. See `docs/REALISM_IMPLEMENTATION_STATUS.md` for limitations and required Editor testing.
