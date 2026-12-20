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

RangHoWorld is no longer set in Sông Đốc. The target setting is an original fictional coastal metropolis inspired by the scale and district variety of Los Santos in GTA V: downtown skyline, suburbs, hillside neighborhoods, coast, airport, harbor, industrial areas, and highway interchanges. The project must not reproduce GTA V's exact map, named locations, proprietary assets, or distinctive protected designs.

The browser scene currently contains an early city-grid / skyline blockout only. It is not a finished large GTA-scale map, and its buildings still need production-quality licensed 3D assets, authored materials, roads, landmarks, and traversal testing.
