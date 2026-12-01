# Kế hoạch thực hiện – Nhóm 1

**Đề tài:** Xây dựng mô hình hệ thống điều hòa và thông gió cho chuồng trại chăn nuôi ứng dụng IoT

## 1. Mục tiêu và tiêu chí hoàn thành

| # | Chức năng | Đạt khi |
|---|---|---|
| M1 | Giám sát | Đọc được nhiệt độ (DHT11) và chất lượng không khí (MQ135) liên tục |
| M2 | Tự động theo nhiệt độ | Đúng 5 trạng thái tại các ngưỡng 28, 29, 30, 31 °C, cả chiều tăng và giảm |
| M3 | Tự động theo khí | Giá trị > 1200 thì quạt 100%; xuống dưới 1100 thì quạt về mức nhiệt độ yêu cầu |
| M4 | Thủ công | Bật/tắt đèn và quạt ở cấp 1, cấp 2 từ Blynk Web |
| M5 | Cloud | Có 2 biểu đồ thời gian thực, 2 biểu đồ lịch sử |
| M6 | Tại chỗ | Màn hình hiển thị khớp với số liệu trên Blynk |
| M7 | Ổn định | Mất Wi-Fi vẫn điều khiển tự động được |

## 2. Quyết định đã chốt

| Vấn đề | Quyết định | Lý do |
|---|---|---|
| Loại màn hình | OLED 0,96" SSD1306 I2C (128×64) | Mô tả đề tài chưa ghi rõ. OLED đủ chỗ cho nhiệt độ, khí, chế độ và trạng thái, chạy thẳng 3,3 V nên không cần mạch chuyển mức |
| Mạch công suất | Module MOSFET D4184 | Đã có sẵn điện trở cực G, đấu dây bằng cầu đấu vít |
| Nhiệt độ và khí mâu thuẫn | Quạt = mức **lớn hơn** giữa hai điều kiện; đèn chỉ theo nhiệt độ | Vừa lạnh vừa ô nhiễm: đèn 100% và quạt 100% |
| Ngưỡng khí | Bật quạt khi > 1200, tắt khi < 1100; từ 1100 đến 1200 giữ trạng thái trước đó | Tránh quạt bật/tắt liên tục quanh ngưỡng |
| Trễ nhiệt độ | Mặc định 0 °C, chỉnh trong `app_config.h` | Chỉ bật trễ nếu thử nghiệm thấy nhấp nháy, vì trễ làm lệch ngưỡng so với đề tài |
| Mất kết nối khi đang thủ công | Sau 60 giây tự về chế độ tự động | Tránh đèn sưởi bật mãi khi không điều khiển được |
| Cảm biến nhiệt lỗi | Lỗi 3 lần liên tiếp thì tắt đèn, báo lỗi trên màn hình | An toàn; quạt vẫn chạy theo khí |

Ngưỡng tắt khí 1100, độ trễ nhiệt độ, xử lý mất kết nối và lỗi cảm biến là phần khác hoặc bổ sung so với đề tài, cần ghi vào báo cáo.

## 3. Linh kiện

### 3.1. Linh kiện chính

- [ ] ESP32 DevKit V1 và cáp USB (loại truyền được dữ liệu)
- [ ] DHT11 (module 3 chân)
- [ ] MQ135 (module có ngõ ra AO)
- [ ] Đèn LED USB 5 V dạng bảng (mô phỏng đèn sưởi) và module USB-A cái
- [ ] Quạt DC 5 V
- [ ] 2 module MOSFET **D4184** (nên mua thêm 1 cái dự phòng). Tránh module IRF520 vì không dẫn hết ở 3,3 V; không dùng relay vì không chạy được mức 50%
- [ ] Màn hình OLED 0,96" SSD1306 I2C loại **4 chân** (không lấy loại SPI 7 chân)
- [ ] Sạc 5 V tối thiểu 2 A và cáp USB cắt đầu (hoặc module USB đực) để lấy 5 V

### 3.2. Linh kiện phụ

- [ ] 1 diode 1N5819 hoặc 1N4007 (mắc song song ngược với quạt)
- [ ] Điện trở 10 kΩ và 15 kΩ (cầu phân áp cho MQ135), tụ 100 nF
- [ ] Tụ 470–1000 µF trên đường nguồn 5 V
- [ ] Breadboard 830 lỗ, dây cắm (nhiều dây cái–đực vì ESP32 đặt ngoài breadboard), đồng hồ vạn năng

## 4. Sơ đồ kết nối

| ESP32 | Nối tới | Ghi chú |
|---|---|---|
| 3V3 | Thanh 3V3: VCC của DHT11 và OLED | |
| GPIO4 | DATA của DHT11 | Module rời không có điện trở kéo lên thì thêm 10 kΩ |
| GPIO34 | Điểm giữa cầu phân áp từ AO của MQ135 | Thuộc ADC1; ADC2 không dùng được khi bật Wi-Fi |
| GPIO25 | PWM/TRIG của module MOSFET đèn | PWM |
| GPIO26 | PWM/TRIG của module MOSFET quạt | PWM |
| GPIO21 / GPIO22 | SDA / SCL của OLED | I2C, nối thẳng |
| GND | GND nguồn 5 V ngoài | **Bắt buộc nối chung GND** |

**Sơ đồ khối:**

```
 Laptop ──USB── ESP32 ──3V3──► thanh 3V3 ──► DHT11, OLED
                  │
                 GND ──────────┐
                               ├── GND chung (bắt buộc)
 Sạc 5V 2A ──► thanh 5V/GND ───┘
                  │
                  ├──► MQ135 (VCC)
                  ├──► Module MOSFET 1 ──► Quạt          ◄── GPIO26 (PWM)
                  └──► Module MOSFET 2 ──► Đèn LED USB   ◄── GPIO25 (PWM)
```

**Module MOSFET (mỗi tải):**

| Chân module | Nối tới |
|---|---|
| PWM / TRIG | GPIO25 (đèn) hoặc GPIO26 (quạt) |
| GND tín hiệu | GND chung |
| Nguồn vào + / − | Thanh 5 V / GND |
| Tải + / − | Dây đỏ / đen của quạt, hoặc VCC / GND của module USB-A cái |

Chữ in trên module mỗi hãng một kiểu, đọc kỹ trước khi vặn dây.

**Cầu phân áp MQ135:**

```
AO ──[10kΩ]──┬──── GPIO34
           [15kΩ]  (tụ 100nF song song)
             │
            GND
```

Lưu ý:

- MQ135 cấp 5 V từ nguồn ngoài (bộ gia nhiệt tốn dòng). Ngõ AO có thể lên tới 5 V nên phải qua cầu phân áp.
- Module MOSFET đóng cắt ở **phía thấp** (giữa tải và GND). Mô tả đề tài ghi "giữa nguồn 5 V và tải", cần sửa lại trong báo cáo cho khớp mạch.
- Không nối +5 V của nguồn ngoài vào chân VIN khi ESP32 đang cấp nguồn bằng USB. Không lấy 5 V cho quạt và đèn từ chân VIN.
- Diode 1N5819 mắc ngược song song với quạt, vạch trắng về phía dây đỏ.
- OLED cấp 3,3 V. Thứ tự chân VCC/GND khác nhau tùy hãng, đọc chữ trên mạch. Địa chỉ I2C thường là `0x3C`, một số loại `0x3D`.
- Nếu thanh nguồn breadboard bị ngắt ở giữa, cắm dây nối hai nửa.

## 5. Phần mềm

### 5.1. Công cụ

- VS Code + PlatformIO, board `esp32doit-devkit-v1`, framework Arduino
- Thư viện: Blynk, DHT sensor library, Adafruit Unified Sensor, Adafruit SSD1306, Adafruit GFX

### 5.2. Cấu trúc thư mục

```
SmartBarnIOT/
├── platformio.ini
├── include/
│   ├── app_config.h      # chân, ngưỡng, chu kỳ
│   └── secrets.h         # Wi-Fi, token Blynk (không đưa lên git)
├── lib/
│   ├── control/          # thuật toán, không phụ thuộc phần cứng
│   ├── sensors/          # DHT11, MQ135
│   ├── actuators/        # PWM đèn, quạt
│   ├── display/          # màn hình
│   └── cloud/            # Blynk
├── src/main.cpp
├── test/test_control/    # kiểm thử thuật toán trên máy tính
└── docs/                 # sơ đồ mạch, ảnh, báo cáo
```

### 5.3. Thuật toán

| Nhiệt độ | Đèn | Quạt |
|---|---|---|
| T < 28 | 100% | 0% |
| 28 ≤ T < 29 | 50% | 0% |
| 29 ≤ T ≤ 30 | 0% | 0% |
| 30 < T ≤ 31 | 0% | 50% |
| T > 31 | 0% | 100% |

```
nếu chế độ TỰ ĐỘNG:
    (đèn, quạt_T) = tra bảng theo nhiệt độ
    nếu khí > 1200:        ô_nhiễm = đúng
    nếu khí < 1100:        ô_nhiễm = sai
    quạt = ô_nhiễm ? 100% : quạt_T
nếu chế độ THỦ CÔNG:
    đèn, quạt = theo công tắc Blynk
xuất PWM, cập nhật màn hình, gửi Blynk
```

Điểm cần chú ý khi lập trình:

- Không dùng `delay()`; dùng `BlynkTimer` hoặc `millis()`.
- Dùng `Blynk.config()` và tự kết nối lại có giới hạn thời gian, không dùng `Blynk.begin()` vì hàm này chặn chương trình khi mất mạng.
- Đọc DHT11 mỗi 2 giây. Lấy trung bình khoảng 20 mẫu cho MQ135.
- Bỏ qua giá trị khí trong 2–3 phút đầu để MQ135 làm nóng.
- PWM 8 bit: 0 / 128 / 255. Quạt khởi động ở 100% khoảng 300 ms rồi mới hạ xuống 50%.
- Tần số PWM quạt bắt đầu ở 1 kHz, đổi nếu quạt kêu hoặc không quay. Cho quạt và đèn dùng hai timer LEDC khác nhau (ví dụ kênh 0 và kênh 2).
- Hàm LEDC khác nhau giữa Arduino-ESP32 2.x (`ledcSetup`, `ledcAttachPin`) và 3.x (`ledcAttach`).

## 6. Cấu hình Blynk

### 6.1. Datastream

| Pin | Tên | Kiểu | Dải |
|---|---|---|---|
| V0 | Nhiệt độ | Double | 0–50 °C |
| V1 | Chất lượng không khí | Integer | 0–4095 |
| V2 | Chế độ | Integer | 0 = Tự động, 1 = Thủ công |
| V3 | Quạt cấp 1 | Integer | 0/1 |
| V4 | Quạt cấp 2 | Integer | 0/1 |
| V5 | Đèn cấp 1 | Integer | 0/1 |
| V6 | Đèn cấp 2 | Integer | 0/1 |
| V7 | Trạng thái | String | Ví dụ "Nóng – Quạt 100%" |

### 6.2. Dashboard web (10 widget)

- 2 biểu đồ thời gian thực: nhiệt độ (vàng), không khí (đỏ)
- 2 biểu đồ lịch sử
- 5 công tắc: chế độ, quạt cấp 1 và 2, đèn cấp 1 và 2
- 1 nhãn trạng thái

### 6.3. Quy tắc công tắc

- Cấp 1 và cấp 2 của cùng thiết bị loại trừ nhau: bật cấp này thì ESP32 tắt công tắc cấp kia.
- Chế độ tự động: bỏ qua thao tác trên công tắc, đồng bộ công tắc theo trạng thái thực.
- Chuyển sang thủ công: giữ nguyên trạng thái đang chạy.
- Kết nối lại: gọi `Blynk.syncVirtual()` để lấy lại chế độ và công tắc.

### 6.4. Giới hạn gói Free

Theo [trang giới hạn của Blynk](https://docs.blynk.io/en/blynk.console/limits) (tra ngày 28/11/2026 qua công cụ tìm kiếm, cần kiểm tra lại trên tài khoản): khoảng 100.000 message/tháng, 10 widget mỗi trang web, 5 thiết bị. Các trang tổng hợp ghi dữ liệu lịch sử lưu 1 tuần. Giới hạn số datastream chưa xác nhận được.

Nếu mỗi lần ghi một giá trị tính là 1 message, gửi 2 giá trị cảm biến sẽ tốn:

| Chu kỳ gửi | Message/ngày chạy liên tục | Thời gian dùng hết 100.000 |
|---|---|---|
| 2 giây | 86.400 | khoảng 1,2 ngày |
| 10 giây | 17.280 | khoảng 5,8 ngày |
| 60 giây | 2.880 | khoảng 35 ngày |

**Đề xuất:** màn hình cập nhật mỗi 2 giây; Blynk gửi mỗi 10 giây khi thử nghiệm và demo, 60 giây khi chạy dài ngày; trạng thái chỉ gửi khi thay đổi. Rút nguồn khi không dùng.

## 7. Lộ trình

| Giai đoạn | Công việc | Kết quả cần có | Ước lượng |
|---|---|---|---|
| 0. Chuẩn bị | Mua linh kiện, cài PlatformIO, tạo tài khoản và template Blynk | Đủ linh kiện, nạp được chương trình nháy LED | 2–3 ngày |
| 1. Cảm biến và màn hình | Đọc DHT11, MQ135; hiển thị | Serial và màn hình ra số hợp lý | 2 ngày |
| 2. Mạch công suất | Lắp 2 module MOSFET, thử PWM 0/50/100% | Đèn và quạt đúng 3 mức, ESP32 không bị reset | 2 ngày |
| 3. Thuật toán tự động | Viết `control`, kiểm thử trên máy tính, tích hợp | Đạt M2, M3 trên mô hình | 2 ngày |
| 4. Blynk | Datastream, dashboard, chế độ thủ công, kết nối lại | Đạt M4, M5, M7 | 3 ngày |
| 5. Hiệu chỉnh | Đo giá trị khí sạch, chỉnh ngưỡng, trễ, tần số PWM | Chạy liên tục 2 giờ không lỗi | 2 ngày |
| 6. Thử nghiệm | Chạy bảng ở mục 8, chụp ảnh, quay video | Bảng kết quả thực đo | 1–2 ngày |
| 7. Báo cáo | Viết báo cáo, slide, tập demo | Hồ sơ nộp | 3 ngày |

Tổng khoảng 17–19 ngày làm việc nếu làm tuần tự. Giai đoạn 1 và 2 làm song song được; phần khung Blynk và báo cáo có thể bắt đầu sớm.

### Phân công theo vai trò

| Vai trò | Phụ trách | Người làm |
|---|---|---|
| Phần cứng | Linh kiện, mạch, mô hình chuồng (GĐ 0, 2) | |
| Firmware | Cảm biến, thuật toán, màn hình (GĐ 1, 3) | |
| Cloud | Blynk, kết nối Wi-Fi (GĐ 4) | |
| Kiểm thử và tài liệu | Hiệu chỉnh, thử nghiệm, báo cáo (GĐ 5–7) | |

## 8. Kế hoạch thử nghiệm

### 8.1. Thuật toán (chạy trên máy tính)

| Đầu vào | Đèn | Quạt |
|---|---|---|
| T = 27,9 | 100 | 0 |
| T = 28,0 | 50 | 0 |
| T = 28,9 | 50 | 0 |
| T = 29,0 | 0 | 0 |
| T = 30,0 | 0 | 0 |
| T = 30,1 | 0 | 50 |
| T = 31,0 | 0 | 50 |
| T = 31,1 | 0 | 100 |
| T = 25, khí = 1300 | 100 | 100 |
| T = 29,5, khí = 1300 | 0 | 100 |
| T = 30,5, khí giảm từ 1300 xuống 900 | 0 | 50 |
| T = 29,5, khí tăng từ 900 lên 1200 | 0 | 0 |
| T = 29,5, khí tăng từ 900 lên 1201 | 0 | 100 |
| T = 29,5, khí giảm từ 1300 xuống 1100 | 0 | 100 |
| T = 29,5, khí giảm từ 1300 xuống 1099 | 0 | 0 |

### 8.2. Trên mô hình

| # | Kịch bản | Mong đợi | Kết quả |
|---|---|---|---|
| T1 | Nhiệt độ phòng khoảng 25 °C | Đèn 100% | |
| T2 | Dùng máy sấy tăng dần nhiệt độ | Đèn 100 → 50 → tắt, quạt 50 → 100 | |
| T3 | Để nguội dần | Thứ tự ngược lại | |
| T4 | Đưa khí bật lửa gần MQ135 (lặp 2 lần) | Vượt 1200 thì quạt 100%; xuống dưới 1100 thì về mức nhiệt độ | |
| T5 | Chế độ thủ công, thử đủ 4 công tắc | Phản hồi đúng, ghi lại độ trễ | |
| T6 | So số liệu màn hình và Blynk | Khớp trong một chu kỳ gửi | |
| T7 | Tắt Wi-Fi khi tự động | Vẫn điều khiển; có mạng thì tự kết nối lại | |
| T8 | Tắt Wi-Fi khi thủ công | Sau 60 giây về tự động | |
| T9 | Rút dây DATA của DHT11 | Đèn tắt, báo lỗi | |

An toàn: để máy sấy cách xa mô hình, chỉ xịt khí bật lửa lượng nhỏ, không đánh lửa, làm ở nơi thoáng và tránh xa nguồn nhiệt.

Cột "Kết quả" chỉ điền sau khi đo thực tế.

## 9. Rủi ro

| Rủi ro | Cách xử lý |
|---|---|
| DHT11 sai số khoảng ±2 °C, phản hồi chậm, độ phân giải thấp trong khi các ngưỡng cách nhau 1 °C | Tăng nhiệt từ từ, ghi rõ hạn chế trong báo cáo; có thể đề xuất DHT22 làm hướng phát triển |
| Giá trị MQ135 thực tế không khớp mức nền 700 và ngưỡng 1100 / 1200 | Cầu phân áp làm thay đổi số đọc. Đo giá trị nền trong không khí sạch rồi đặt lại ngưỡng |
| MQ135 không đo được riêng NH₃ hay CO₂ | Gọi là "chỉ số chất lượng không khí" (giá trị ADC thô, 0–4095), không ghi ppm |
| ESP32 reset khi quạt chạy | Thêm diode, tụ lọc, kiểm tra nguồn và dây GND |
| Quạt không quay ở 50% | Tăng thời gian khởi động 100% hoặc đổi tần số PWM |
| Wi-Fi nơi demo không dùng được | ESP32 chỉ hỗ trợ 2,4 GHz; chuẩn bị điểm phát từ điện thoại |
| Hết hạn mức message trước ngày demo | Theo dõi mức dùng, giãn chu kỳ gửi |

## 10. Sản phẩm bàn giao

- [ ] Mô hình hoạt động
- [ ] Mã nguồn kèm `README.md` hướng dẫn nạp và cấu hình
- [ ] Sơ đồ mạch
- [ ] Dashboard Blynk
- [ ] Báo cáo (ghi rõ loại màn hình, đơn vị đo khí, quy tắc ưu tiên)
- [ ] Slide và video demo
