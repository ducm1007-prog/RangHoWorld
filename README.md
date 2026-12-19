# RANGHO WORLD — Prototype 0.1

Bản prototype chơi đơn 3D chạy trên trình duyệt, ưu tiên iPhone Safari ở chế độ ngang.

## Có trong bản thử nghiệm
- Môi trường 3D lấy cảm hứng từ Sông Đốc: đường phố, nhà dân, chợ, quán cà phê, sông và bến tàu cá.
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
