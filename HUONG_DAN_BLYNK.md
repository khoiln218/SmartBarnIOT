# Hướng dẫn cấu hình Blynk (chi tiết)

Viết theo [tài liệu Blynk](https://docs.blynk.io/en/) tra ngày 28/11/2026, **chưa thử trên tài khoản thật**. Tên nút và bố cục trên giao diện có thể khác đôi chút. Cập nhật ngày 01/12/2026 theo mạch dùng OLED và module MOSFET.

**Mục lục:** [Kết nối nhanh](#kết-nối-nhanh) · [0. Chuẩn bị](#0-chuẩn-bị) · [1. Tài khoản](#1-tạo-tài-khoản) · [2. Template](#2-tạo-template) · [3. Datastream](#3-tạo-datastream) · [4. Dashboard](#4-thiết-kế-dashboard-web) · [5. Device](#5-tạo-device-và-lấy-token) · [6. Dự án](#6-điền-thông-tin-vào-dự-án) · [7. Chạy](#7-build-và-chạy) · [8. Kiểm tra](#8-kiểm-tra) · [9. Lỗi](#9-lỗi-thường-gặp) · [10. Hạn mức](#10-hạn-mức-và-số-message)

## Kết nối nhanh

Dành cho người đã quen Blynk. Chưa quen thì làm lần lượt từ mục 0.

- [ ] Đăng ký tại [blynk.cloud](https://blynk.cloud), bật **Developer Mode** (mục 1)
- [ ] Tạo template `SmartBarn`: ESP32, WiFi (mục 2)
- [ ] Tạo 8 datastream V0–V7 đúng kiểu dữ liệu, bật Sync cho V2–V6 (mục 3)
- [ ] Tạo dashboard: 5 công tắc, 1 nhãn, 4 biểu đồ, bấm **Save** (mục 4)
- [ ] Tạo device, chép Template ID, Template Name, Auth Token (mục 5)
- [ ] Dán vào `include/secrets.h` (mục 6)
- [ ] Mô phỏng: `pio run -e wokwi` rồi **Wokwi: Start Simulator**. Mạch thật: `pio run -e esp32 -t upload` (mục 7)
- [ ] Device hiện **Online**, thử theo mục 8

## 0. Chuẩn bị

- Máy tính có trình duyệt và kết nối Internet.
- Một email để đăng ký.
- Dự án đã chạy được trên Wokwi (xem [README.md](README.md)).

Cách các phần nối với nhau:

```
ESP32 (Wokwi hoặc thật) ──Wi-Fi──► Blynk Cloud ◄──trình duyệt── Dashboard web
        gửi V0, V1, V7  ───────────►
        ◄──────────── nhận lệnh V2–V6
```

| Khái niệm | Ý nghĩa |
|---|---|
| Template | Bản thiết kế chung: datastream và dashboard |
| Datastream | Một kênh dữ liệu, gắn với một Virtual Pin (V0, V1…) |
| Device | Một thiết bị cụ thể tạo từ template, có token riêng |
| Auth Token | Chuỗi bí mật để ESP32 đăng nhập vào đúng device |

## 1. Tạo tài khoản

1. Mở [blynk.cloud](https://blynk.cloud), chọn đăng ký.
2. Nhập email, đồng ý điều khoản, bấm **Continue**.
3. Mở email của Blynk, bấm **Create Password**.
4. Đặt mật khẩu, bấm **Continue**, điền hồ sơ.
5. Đăng nhập bằng **Log In**.
6. Bấm **My Profile** (góc trên bên phải), bật công tắc **Developer Mode**.

Nếu không bật Developer Mode thì không tạo và sửa được template.

## 2. Tạo template

1. Mở **Developer Zone**, vào mục template (**My Templates**).
2. Bấm **+ New Template**.
3. Điền:

| Trường | Giá trị | Ghi chú |
|---|---|---|
| Name | `SmartBarn` | Chỉ gồm chữ, số, khoảng trắng |
| Hardware | ESP32 | |
| Connection Type | WiFi | |
| Description | Điều hòa và thông gió chuồng trại | Không bắt buộc |

4. Bấm **Done**.

Template có các tab **Info**, **Datastreams**, **Metadata**, **Events**, **Web Dashboard**. Đề tài chỉ cần **Datastreams** và **Web Dashboard**.

## 3. Tạo datastream

### 3.1. Thao tác cho mỗi datastream

1. Mở tab **Datastreams** (bấm **Edit** nếu template đang ở chế độ xem).
2. Bấm **New Datastream**, chọn **Virtual Pin**.
3. Điền các ô theo bảng ở mục 3.2.
4. Lưu datastream rồi làm tiếp cái kế tiếp.

### 3.2. Giá trị cần điền

| Datastream Name | Virtual Pin | Data Type | Units | Min | Max | Decimals | Default |
|---|---|---|---|---|---|---|---|
| Nhiet do | V0 | Double | Celsius | 0 | 50 | `#.#` | 0 |
| Chat luong khong khi | V1 | Integer | để trống | 0 | 4095 | | 0 |
| Che do | V2 | Integer | | 0 | 1 | | 0 |
| Quat cap 1 | V3 | Integer | | 0 | 1 | | 0 |
| Quat cap 2 | V4 | Integer | | 0 | 1 | | 0 |
| Den cap 1 | V5 | Integer | | 0 | 1 | | 0 |
| Den cap 2 | V6 | Integer | | 0 | 1 | | 0 |
| Trang thai | V7 | String | | | | | |

Lưu ý:

- **Virtual Pin và Data Type phải đúng như bảng.** Tên và màu thì đặt tùy ý.
- **Min, Max:** giá trị ngoài khoảng sẽ bị Blynk cắt về Min hoặc Max.

### 3.3. Cài đặt nâng cao

| Datastream | History | Sync |
|---|---|---|
| V0, V1 | **1 Minute AVG**, hoặc **High-Resolution (RAW)** nếu muốn giữ từng lần gửi | không cần |
| V2–V6 | giữ mặc định | bật **Sync with the latest server value on reconnect** |
| V7 | giữ mặc định | không cần |

- **Last Value** chỉ giữ giá trị mới nhất, nên biểu đồ của V0 và V1 sẽ không có lịch sử.
- Không bật **Invalidate after** và **Wait for confirmation from device**.

Xong 8 datastream, bấm **Save**.

## 4. Thiết kế dashboard web

### 4.1. Thao tác chung

1. Mở tab **Web Dashboard**, bấm **Edit** nếu cần.
2. Kéo widget từ **Widget Box** thả vào khung.
3. Rê chuột lên widget, bấm biểu tượng bánh răng (**Configure**).
4. Điền cài đặt rồi lưu widget.
5. Kéo góc widget để đổi kích thước, kéo thân widget để di chuyển.

### 4.2. Bố cục gợi ý

```
┌───────────┬──────────────────────────────────────┐
│  Chế độ   │  Trạng thái                          │
├───────────┼───────────┬───────────┬──────────────┤
│ Quạt cấp 1│ Quạt cấp 2│ Đèn cấp 1 │ Đèn cấp 2    │
├───────────┴───────────┼───────────┴──────────────┤
│ Nhiệt độ              │ Chất lượng không khí     │
├───────────────────────┼──────────────────────────┤
│ Lịch sử nhiệt độ      │ Lịch sử chất lượng KK    │
└───────────────────────┴──────────────────────────┘
```

### 4.3. Năm công tắc (widget Switch)

| Title | Datastream | ON VALUE | OFF VALUE | ON LABEL | OFF LABEL |
|---|---|---|---|---|---|
| Chế độ | V2 | 1 | 0 | Thủ công | Tự động |
| Quạt cấp 1 | V3 | 1 | 0 | Bật | Tắt |
| Quạt cấp 2 | V4 | 1 | 0 | Bật | Tắt |
| Đèn cấp 1 | V5 | 1 | 0 | Bật | Tắt |
| Đèn cấp 2 | V6 | 1 | 0 | Bật | Tắt |

Để nhập nhãn, bật **Show on/off labels**. Để **Hide widget name** tắt, giúp phân biệt các công tắc.

Không cần cấu hình cho cấp 1 và cấp 2 loại trừ nhau, ESP32 tự làm việc này.

### 4.4. Trạng thái (widget Label)

| Cài đặt | Giá trị |
|---|---|
| Title | Trạng thái |
| Datastream | V7 |
| Show level | tắt |

Kéo widget đủ rộng cho chuỗi dài nhất, ví dụ `Hơi nóng - Khí ô nhiễm | Đèn 0% - Quạt 100%`.

### 4.5. Biểu đồ (widget Chart)

| Chart Title | Datastream | Chart Type | Color | Trục Y gợi ý |
|---|---|---|---|---|
| Nhiệt độ | V0 | Line | Vàng | 0–50 |
| Chất lượng không khí | V1 | Line | Đỏ | 0–4095 |
| Lịch sử nhiệt độ | V0 | Area | Vàng | 0–50 |
| Lịch sử chất lượng không khí | V1 | Area | Đỏ | 0–4095 |

Với mỗi biểu đồ:

1. Nhập **Chart Title**.
2. Chọn datastream trong mục **Datastreams**.
3. Mở **Edit Chart** bên cạnh datastream, chọn **CHART TYPE** và **Color**.
4. Để trục Y theo Min/Max của datastream thì tắt **Autoscale**. Muốn thấy rõ dao động nhỏ thì bật.

**Khoảng thời gian:** trên trang dashboard của device, chọn bằng các nút **Time Period** ở phía trên. Tài liệu không nói rõ các biểu đồ có chọn khoảng thời gian riêng được không.

- Nếu đặt riêng được: 2 biểu đồ đầu xem dữ liệu mới nhất, 2 biểu đồ lịch sử xem 1 ngày hoặc 1 tuần.
- Nếu dùng chung: 4 biểu đồ sẽ giống nhau từng đôi. Giữ 2 biểu đồ, đổi **Time Period** để xem hiện tại hoặc lịch sử, và ghi cách làm này vào báo cáo.

Nếu Blynk không cho thêm đủ 10 widget do giới hạn gói Free, bỏ 2 biểu đồ lịch sử và làm theo cách dùng chung.

Cuối cùng bấm **Save** (góc trên bên phải) để lưu template.

## 5. Tạo device và lấy token

1. Mở **Devices**, bấm **Create New Device** (hoặc **+ New Device**).
2. Chọn tạo từ template.
3. Chọn template `SmartBarn`, đặt tên, ví dụ `Chuong 01`, rồi tạo.
4. Bấm tên device để mở, vào **Developer Tools → General**.
5. Ở mục **Firmware Configuration**, bấm để chép **Template ID**, **Template Name**, **Auth Token**.

Nếu sau này sửa template mà device không đổi theo, tải lại trang. Vẫn không đổi thì xóa device, tạo lại và chép token mới.

## 6. Điền thông tin vào dự án

Mở `include/secrets.h` (chưa có thì chép từ `include/secrets.example.h`):

```cpp
#pragma once

#define BLYNK_TEMPLATE_ID "TMPL..."        // chép từ Firmware Configuration
#define BLYNK_TEMPLATE_NAME "SmartBarn"    // đúng tên template
#define BLYNK_AUTH_TOKEN "token-cua-ban"   // không để khoảng trắng thừa

#ifdef SIMULATION
#define WIFI_SSID "Wokwi-GUEST"            // giữ nguyên khi mô phỏng
#define WIFI_PASSWORD ""
#define WIFI_CHANNEL 6
#else
#define WIFI_SSID "ten-wifi"               // chỉ dùng cho ESP32 thật
#define WIFI_PASSWORD "mat-khau"
#define WIFI_CHANNEL 0
#endif
```

| Chạy ở đâu | Cần sửa |
|---|---|
| Wokwi | 3 dòng `BLYNK_...` |
| ESP32 thật | 3 dòng `BLYNK_...`, cộng `WIFI_SSID` và `WIFI_PASSWORD` ở nhánh `#else` |

- Giữ nguyên tên các macro, chỉ thay nội dung trong dấu ngoặc kép.
- Một token ứng với một device. Không chạy mô phỏng và mạch thật cùng lúc với chung token, vì cả hai sẽ cùng gửi và nhận trên một device.

Bảo mật:

- Token giống mật khẩu: không gửi vào chat, che đi khi chụp màn hình.
- Không đưa `include/secrets.h` lên git (đã có trong `.gitignore`).
- Firmware đã build có chứa token, nên không gửi thư mục `.pio` cho người khác.

## 7. Build và chạy

Sau mỗi lần sửa `secrets.h` phải build lại.

### 7.1. Mô phỏng trên Wokwi

1. Dừng mô phỏng đang chạy.
2. Trong terminal tại thư mục dự án: `pio run -e wokwi`, chờ dòng `SUCCESS`.
3. Nhấn `F1`, chọn **Wokwi: Start Simulator**.

### 7.2. ESP32 thật

1. Đấu dây theo mục 4 của [KE_HOACH.md](KE_HOACH.md).
2. Chuẩn bị Wi-Fi **2,4 GHz**. Nếu dùng điểm phát từ điện thoại, chọn băng tần 2,4 GHz (iPhone: bật **Maximize Compatibility**).
3. Cắm ESP32 bằng cáp USB truyền được dữ liệu.
4. Chạy `pio run -e esp32 -t upload`. Nếu dừng ở `Connecting...`, giữ nút **BOOT** trên board đến khi bắt đầu nạp.
5. Chạy `pio device monitor` để xem Serial.

Trong 2,5 phút đầu, MQ135 đang làm nóng: OLED hiện `Khi  : lam nong...`, V1 chưa có dữ liệu và quạt chưa phản ứng theo khí.

### 7.3. Dấu hiệu kết nối thành công

Serial có nội dung tương tự:

```
Lenh: auto | manual | den 0|50|100 | quat 0|50|100
      net off|on | dht off|on | help
[1234] Connecting to blynk.cloud:80
[1500] Ready (ping: 40ms).
    7s [TU DONG]  T=25.0 G=700 | den=100 quat=0
```

Trên Blynk, device chuyển sang **Online**. Mở device, vào tab **Dashboard** để xem.

Không có Blynk thì thiết bị vẫn tự điều khiển. Khi mất kết nối, chương trình thử lại mỗi 30 giây.

## 8. Kiểm tra

### 8.1. Chế độ tự động

Công tắc **Chế độ** ở Tự động. Đổi nhiệt độ, giữ chỉ số khí dưới 1100:

- **Mô phỏng:** bấm vào DHT22 để đổi nhiệt độ, kéo biến trở để đổi chỉ số khí.
- **Mạch thật:** dùng máy sấy để xa, tăng nhiệt từ từ; đưa một lượng nhỏ khí bật lửa (không đánh lửa) gần MQ135, ở nơi thoáng và xa nguồn nhiệt. DHT11 có độ phân giải thô và sai số khoảng ±2 °C nên không đặt được đúng từng giá trị trong bảng.

| Nhiệt độ | Nhãn trạng thái | Công tắc đang bật |
|---|---|---|
| 25 | `Lạnh \| Đèn 100% - Quạt 0%` | Đèn cấp 2 |
| 28,5 | `Hơi lạnh \| Đèn 50% - Quạt 0%` | Đèn cấp 1 |
| 29,5 | `Tối ưu \| Đèn 0% - Quạt 0%` | Không có |
| 30,5 | `Hơi nóng \| Đèn 0% - Quạt 50%` | Quạt cấp 1 |
| 32 | `Nóng \| Đèn 0% - Quạt 100%` | Quạt cấp 2 |

Kéo khí lên trên 1200: nhãn thêm `Khí ô nhiễm`, Quạt cấp 2 bật.

Nhãn và công tắc đổi ngay. Biểu đồ đổi ở lần gửi kế tiếp, tối đa 10 giây.

### 8.2. Chế độ thủ công và mất mạng

| # | Thao tác | Mong đợi |
|---|---|---|
| 1 | Gạt **Chế độ** sang Thủ công | OLED hiện `THU CONG`, công suất giữ nguyên |
| 2 | Bật **Quạt cấp 1**, rồi **Quạt cấp 2** | Quạt 50% rồi 100%, công tắc cấp 1 tự tắt |
| 3 | Tắt **Quạt cấp 2** | Quạt 0% |
| 4 | Bật **Đèn cấp 1**, rồi **Đèn cấp 2** | Tương tự quạt |
| 5 | Khởi động lại mô phỏng hoặc nhấn nút **EN** trên board | Chế độ và công tắc được lấy lại từ Blynk |
| 6 | Gõ `net off`, đợi 60 giây | Thiết bị tự về tự động |
| 7 | Gõ `net on` | Kết nối lại, lấy chế độ đang lưu trên Blynk |
| 8 | Gạt về Tự động, bấm thử một công tắc | Công tắc tự trở lại trạng thái thực |

Ở bước 7, Blynk vẫn lưu chế độ Thủ công nên thiết bị sẽ **quay lại thủ công** và bật lại theo công tắc. Đây là cách code đang làm theo kế hoạch.

Nếu bước 5 không lấy lại được trạng thái, kiểm tra tùy chọn Sync của V2–V6 (mục 3.3).

## 9. Lỗi thường gặp

| Hiện tượng | Nguyên nhân có thể | Cách xử lý |
|---|---|---|
| Serial báo `Chua co token Blynk` | Token rỗng hoặc chưa build lại | Sửa `secrets.h`, build, khởi động lại |
| Serial báo `Invalid auth token` | Chép sai token | Chép lại từ Developer Tools |
| Nạp mạch thật báo lỗi cổng hoặc không thấy board | Cáp chỉ sạc, hoặc thiếu driver USB (CP2102 / CH340) | Đổi cáp, cài driver đúng chip |
| Nạp dừng ở `Connecting...` | Board không tự vào chế độ nạp | Giữ nút **BOOT** |
| OLED tối, Serial báo `Khong tim thay OLED` | Sai dây hoặc sai địa chỉ I2C | Kiểm tra SDA 21, SCL 22; đổi `OLED_ADDRESS` thành `0x3D` |
| V1 không có dữ liệu lúc mới bật | MQ135 đang làm nóng | Chờ 2,5 phút (mô phỏng: 5 giây) |
| ESP32 thật khởi động lại khi quạt chạy | Nguồn yếu hoặc thiếu GND chung | Xem mục 4 của [KE_HOACH.md](KE_HOACH.md) |
| Không có dòng `Connecting` | Chưa có Wi-Fi | Mô phỏng: giữ `Wokwi-GUEST`. Thật: kiểm tra tên, mật khẩu, băng tần 2,4 GHz |
| Có `Connecting` nhưng không `Ready` | Mạng chặn kết nối tới Blynk | Đổi mạng; chương trình thử lại sau |
| Device Online nhưng widget trống | Sai Virtual Pin hoặc Data Type | Đối chiếu bảng 3.2 |
| Công tắc tự bật lại | Đang ở tự động | Chuyển sang Thủ công |
| Biểu đồ lịch sử trống | V0, V1 đang để Last Value, hoặc chạy chưa đủ lâu | Đổi History, chờ thêm vài phút |
| Dữ liệu ngừng cập nhật sau vài ngày | Có thể đã hết hạn mức message | Xem mục 10 |

## 10. Hạn mức và số message

Gói Free theo [trang giới hạn](https://docs.blynk.io/en/blynk.console/limits): 10 template, 5 device, 1 người dùng, 50 datastream mỗi template, 100.000 message mỗi tháng.

Theo [tài liệu về message](https://docs.blynk.io/en/message-usage.md), mỗi lần `Blynk.virtualWrite` tính 1 message.

| Chu kỳ gửi nhiệt độ và khí | Message mỗi ngày chạy liên tục | Hết 100.000 sau |
|---|---|---|
| 10 giây (đang dùng) | 17.280 | khoảng 5,8 ngày |
| 60 giây | 2.880 | khoảng 35 ngày |

Công tắc và trạng thái chỉ gửi khi thay đổi, cộng thêm một ít vào số trên. Tắt mô phỏng hoặc rút nguồn khi không dùng. Muốn chạy dài ngày, sửa `CLOUD_SEND_INTERVAL_MS` trong `include/app_config.h` thành `60000` rồi build lại.
