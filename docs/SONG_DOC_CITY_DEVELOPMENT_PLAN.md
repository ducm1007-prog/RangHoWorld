# RangHoWorld — SÔNG ĐỐC CITY | Kế hoạch phát triển

## Mục tiêu
Phát triển RANGHO WORLD thành game thế giới mở chơi đơn, lấy cảm hứng từ Sông Đốc, Trần Văn Thời, Cà Mau. NPC thay cho người chơi trực tuyến. Ưu tiên gameplay có thể kiểm thử trước chất lượng hình ảnh. Mục tiêu dung lượng nội dung dài hạn khoảng 2–5 GB, tải tài nguyên theo khu vực.

## Trạng thái nền tảng hiện tại
Repository hiện có prototype Three.js chạy trên trình duyệt, điều khiển cảm ứng ngang, nhân vật, xe máy mẫu, NPC di chuyển theo tuyến đơn giản, thời tiết, ba lô, tiền và lưu localStorage. Đây chưa phải game hoàn chỉnh, chưa phải bản Unity/Unreal native cho iPhone.

## Nguyên tắc bắt buộc
- Không coi mesh mặt tiền là nhà có thể khám phá: mỗi công trình được đánh dấu playable phải có interior, cửa, lối đi và collision đã kiểm thử.
- Dùng collision capsule/box phù hợp, raycast hoặc physics queries cho tương tác; không cho nhân vật, NPC hay xe đi xuyên collider.
- NPC dùng navigation graph/navmesh có kiểm tra đường đi, tránh vật cản, trạng thái công việc và bộ phát hiện stuck/recovery có giới hạn; không teleport xuyên vật thể.
- Chỉ hiển thị nút hành động khi hành động tương ứng khả dụng; mọi nút phải có callback và trạng thái phản hồi.
- Lưu game có version schema, kiểm tra dữ liệu và cơ chế migration.
- Kiểm thử trên iPhone thật: FPS, bộ nhớ, nhiệt, pin, mất WebGL context, xoay màn hình và resume.

## Các giai đoạn

### P0 — Nền tảng chơi được
- Chuẩn hóa scene, input abstraction cho touch/gamepad/keyboard, camera first/third person.
- Player controller có grounded/jump/sprint/sit/interact và collision.
- Thiết lập hệ tọa độ, khu vực, điểm spawn, save/load có version.
- HUD ngang iPhone, minimap, inventory và điện thoại; kiểm thử từng nút.

### P1 — Khu vực Sông Đốc có thể khám phá
- Dựng blockout có tỷ lệ cho trục đường, khu dân cư, chợ, trường, cầu, bến tàu, cảng cá, sông và hẻm.
- Tách khu vực thành scene/chunk; streaming theo khoảng cách.
- Bổ sung biển hiệu tiếng Việt, vật liệu địa phương và landmark có căn cứ; không tuyên bố bản đồ chính xác nếu chưa đối chiếu dữ liệu thực địa.

### P2 — Nhà và nội thất
- Bộ prefab nhà theo kiểu nhà phố, nhà ven sông, cửa hàng, quán ăn.
- Interior gồm phòng khách, ngủ, bếp, vệ sinh; furniture collider và điểm tương tác.
- Cửa có hinge/animation, trigger và trạng thái save.
- Automated test: vào/ra cửa, collision tường/cột/hàng rào, kẹt cửa, NPC path qua cửa.

### P3 — NPC và giao thông
- NPC có lịch ngày/đêm, việc làm, mua bán, ăn uống, hội thoại tiếng Việt.
- Navmesh/waypoint có avoidance và stuck detector; log nguyên nhân kẹt và recovery an toàn.
- Xe đường bộ và đường thủy có lane/route, dừng, rẽ, tránh va chạm; kiểm thử giao lộ và bến.

### P4 — Phương tiện và kinh tế
- Xe máy số, tay ga, xe điện, ô tô, bán tải, xe tải, ghe, tàu cá.
- Vật lý, nhiên liệu/pin, âm thanh riêng, gara, mua bán, gửi xe.
- Tiền mặt, ngân hàng giả lập, cửa hàng, nhà và đồ trang trí.

### P5 — Hoạt động và nhiệm vụ
- Giao hàng, câu cá, đi chợ, ăn uống, việc làm, nhiệm vụ chính/phụ, khám phá bí mật.
- Hệ thống tương tác dùng chung; nhiệm vụ có điều kiện hoàn thành và lưu trạng thái.

### P6 — Tối ưu và phát hành iPhone
- Asset bundles/addressable theo chunk; LOD, occlusion, texture compression, pooled NPC/traffic.
- Kiểm thử CPU/GPU/RAM, pin/nhiệt và thiết bị iPhone mục tiêu.
- Build native iOS cần Unity/Unreal, signing/provisioning và kiểm thử trên thiết bị; bản web prototype không thay thế được bước này.

## Tiêu chí bàn giao
Không gọi là hoàn chỉnh cho tới khi có build iPhone cài/chạy được và checklist kiểm thử đạt: collision player/NPC/vehicle, cửa và interior, NPC stuck recovery, phương tiện, hoạt động, save/load, hiệu năng và crash/resume. Mọi tính năng chưa triển khai phải được ghi rõ là chưa có, không mô phỏng bằng nút giả.

## Bổ sung: thống nhất tên dự án
- **RangHoWorld và SÔNG ĐỐC CITY là cùng một trò chơi/dự án**, không phải hai game, hai chế độ hay hai repository khác nhau.
- Tên dự án/repository dùng trong mã nguồn, quản lý công việc và phát hành là **RangHoWorld**.
- **SÔNG ĐỐC CITY** là tên gọi/thương hiệu của thế giới mở và bối cảnh Sông Đốc bên trong chính RangHoWorld.
- Toàn bộ yêu cầu gameplay, nội dung, địa điểm, đồ họa, NPC, phương tiện, kinh tế, nhiệm vụ, điều khiển iPhone và các tiêu chí kiểm thử đã nêu trước đây đều tiếp tục áp dụng cho **RangHoWorld**. Phần bổ sung này chỉ làm rõ cách gọi, không thay thế, thu hẹp hay xóa bất kỳ yêu cầu nào.
