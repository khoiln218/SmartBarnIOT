# SmartBarnIOT – Nhóm 1

Hệ thống điều hòa và thông gió cho chuồng trại, chạy được trên trình giả lập Wokwi và ESP32 thật. Thiết kế chi tiết: [KE_HOACH.md](KE_HOACH.md).

## Chạy mô phỏng

Cần VS Code, PlatformIO và extension **Wokwi for VS Code**.

1. Mở thư mục dự án trong VS Code.
2. Nếu chưa có `include/secrets.h`, chép từ `include/secrets.example.h`.
3. Build: `pio run -e wokwi`
4. Lần đầu: nhấn `F1`, chọn **Wokwi: Request a new License**.
5. Nhấn `F1`, chọn **Wokwi: Start Simulator**.

Sau mỗi lần sửa code phải build lại, Wokwi không tự biên dịch.

## Khác biệt giữa mô phỏng và phần cứng thật

| Thật | Trong Wokwi |
|---|---|
| DHT11 | DHT22 |
| MQ135 và cầu phân áp | Biến trở nối thẳng GPIO34 |
| Module MOSFET và đèn LED USB | Điện trở và LED cam |
| Module MOSFET và quạt | Điện trở và LED xanh (độ sáng thể hiện công suất) |
| MQ135 làm nóng 2,5 phút | 5 giây |

Mô phỏng không kiểm tra được mạch công suất, nguồn điện và đặc tính cảm biến thật.

## Màn hình OLED

```
SMART BARN    TU DONG
─────────────────────
Nhiet: 25.0 C
Khi  : 700
Den  : 100%
Quat : 0%
```

Góc trên phải là chế độ (`TU DONG` / `THU CONG`). Dòng khí thêm `O NHIEM` khi không khí ô nhiễm, và hiện `lam nong...` khi MQ135 chưa sẵn sàng.

## Kịch bản thử

Trong khi mô phỏng, bấm vào cảm biến DHT22 để đổi nhiệt độ, kéo biến trở để đổi chỉ số khí (0–4095).

| # | Thao tác | Mong đợi |
|---|---|---|
| T1 | Để mặc định 25 °C | Đèn 100, quạt 0 |
| T2 | Tăng lần lượt 28 → 29 → 30,5 → 32 | Đèn 50 → tắt, quạt 50 → 100 |
| T3 | Giảm ngược lại | Thứ tự ngược lại |
| T4 | Kéo khí lên trên 1200, rồi xuống dưới 1100 | Quạt 100, sau đó về mức theo nhiệt độ |
| T5 | Gõ `manual`, rồi `den 50`, `quat 100` | Đúng mức đã chọn |
| T7 | Ở `auto`, gõ `net off` rồi đổi nhiệt độ | Vẫn điều khiển bình thường |
| T8 | Ở `manual`, gõ `net off`, đợi 60 giây | Tự về tự động |
| T9 | Gõ `dht off`, đợi khoảng 6 giây | Đèn tắt, OLED báo `LOI` |

Serial in một dòng trạng thái khi có thay đổi, nếu không đổi thì nhắc lại mỗi 10 giây. Số đầu dòng là số giây từ lúc khởi động:

```
    2s [TU DONG]  T=25.0 G=701 (dang lam nong) | den=100 quat=0
    5s [TU DONG]  T=25.0 G=701 | den=100 quat=0
```

Lệnh gõ trong cửa sổ Serial của Wokwi, kết thúc bằng Enter:

| Lệnh | Tác dụng |
|---|---|
| `auto`, `manual` | Đổi chế độ |
| `den 0`, `den 50`, `den 100` | Đặt công suất đèn (chế độ thủ công) |
| `quat 0`, `quat 50`, `quat 100` | Đặt công suất quạt (chế độ thủ công) |
| `net off`, `net on` | Giả lập mất mạng và có mạng lại |
| `dht off`, `dht on` | Giả lập lỗi cảm biến nhiệt |
| `help` | Xem danh sách lệnh |

## Kết nối Blynk

Không có token thì chương trình vẫn chạy, chỉ bỏ qua phần cloud. Hướng dẫn chi tiết: [HUONG_DAN_BLYNK.md](HUONG_DAN_BLYNK.md).

1. Trên Blynk Console, tạo template (ESP32, Wi-Fi) với các datastream V0–V7 theo mục 6 của kế hoạch.
2. Tạo dashboard web và một device từ template.
3. Điền `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, `BLYNK_AUTH_TOKEN` vào `include/secrets.h`.
4. Build lại và chạy mô phỏng. Wokwi dùng Wi-Fi `Wokwi-GUEST`.

`include/secrets.h` đã nằm trong `.gitignore`, không đưa file này lên git.

## Phần cứng thật

Hướng dẫn lắp ráp, nạp và hiệu chỉnh từng bước: [HUONG_DAN_LAP_RAP.md](HUONG_DAN_LAP_RAP.md).

Điền Wi-Fi trong `include/secrets.h` (nhánh `#else`), rồi chạy `pio run -e esp32 -t upload`. Đấu dây theo mục 4 của kế hoạch.

## Kiểm thử thuật toán

```
pio test -e native
```

## Cấu trúc

| Đường dẫn | Nội dung |
|---|---|
| `diagram.json`, `wokwi.toml` | Sơ đồ và cấu hình Wokwi |
| `include/app_config.h` | Chân, ngưỡng, chu kỳ |
| `lib/control` | Thuật toán, không phụ thuộc phần cứng |
| `lib/sensors`, `lib/actuators`, `lib/display`, `lib/cloud` | Cảm biến, PWM, OLED, Blynk |
| `src/main.cpp` | Vòng lặp chính và lệnh Serial |
| `test/test_control` | Kiểm thử thuật toán |
