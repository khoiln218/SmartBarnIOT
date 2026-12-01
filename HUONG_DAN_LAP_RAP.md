# Hướng dẫn lắp ráp và chạy trên linh kiện thật – Nhóm 1

Viết theo mã nguồn của dự án. Mạch này **chưa được lắp và chạy thử trên phần cứng thật**. Chữ in trên module mỗi hãng một kiểu, luôn đối chiếu với module đang cầm.

**Mục lục:** [1. An toàn](#1-quy-tắc-an-toàn) · [2. Chuẩn bị](#2-chuẩn-bị) · [3. Sơ đồ](#3-sơ-đồ-tổng-thể) · [4. Nguồn](#bước-1--nguồn-và-breadboard) · [5. ESP32](#bước-2--esp32-nạp-thử) · [6. OLED](#bước-3--màn-hình-oled) · [7. DHT11](#bước-4--cảm-biến-dht11) · [8. MQ135](#bước-5--cảm-biến-mq135) · [9. Quạt và đèn](#bước-6--module-mosfet-quạt-và-đèn) · [10. Chạy toàn bộ](#bước-7--chạy-toàn-hệ-thống) · [11. Hiệu chỉnh](#bước-8--hiệu-chỉnh-ngưỡng-khí) · [12. Blynk](#bước-9--kết-nối-blynk) · [13. Chạy độc lập](#bước-10--chạy-không-cần-máy-tính) · [14. Mô hình chuồng](#bước-11--gắn-lên-mô-hình-chuồng) · [15. Lỗi](#xử-lý-lỗi)

## 1. Quy tắc an toàn

- **Rút cả USB và adapter trước khi cắm, rút hay sửa bất kỳ dây nào.**
- Không nối 5 V vào chân `3V3` hay bất kỳ chân GPIO nào của ESP32.
- Không nối 5 V của adapter vào `VIN` khi đang cắm USB.
- GND của ESP32 và GND của adapter **phải nối chung**.
- Cắm xong mỗi bước, kiểm tra lại dây rồi mới cấp điện. Thấy nóng bất thường hoặc có mùi khét thì rút điện ngay.
- Cảm biến MQ135 nóng khi hoạt động, đó là bình thường. Không đặt sát bìa, nhựa mỏng.

## 2. Chuẩn bị

### 2.1. Linh kiện

Xem [MUA_LINH_KIEN.md](MUA_LINH_KIEN.md). Cần thêm đồng hồ vạn năng, tua vít nhỏ. Nếu mua DHT11 loại trần 4 chân thì cần thêm một điện trở 10 kΩ.

### 2.2. Phần mềm

1. Cài VS Code và extension **PlatformIO**.
2. Cài driver USB nếu máy không nhận board: **CP2102** (hoặc CH340, tùy chip trên board).
3. Mở thư mục dự án. Nếu chưa có `include/secrets.h`, chép từ `include/secrets.example.h`. Để `BLYNK_AUTH_TOKEN` rỗng cho đến bước 9.

Luôn dùng môi trường **`esp32`** cho mạch thật. Bản `wokwi` đọc cảm biến DHT22 nên số đo trên DHT11 sẽ sai.

## 3. Sơ đồ tổng thể

![Sơ đồ lắp ráp](docs/so-do-lap-rap.png)

Bản phóng to không vỡ hình: [so-do-lap-rap.svg](docs/so-do-lap-rap.svg). Các đường dọc 3V3, GND, 5V trong hình tương ứng với thanh nguồn trên breadboard.

Dạng rút gọn:

```
 Laptop ──USB── ESP32 ──3V3──► thanh 3V3 ──► DHT11, OLED
                  │
                 GND ──────────┐
                               ├── GND chung
 Adapter 5V 2A ─► thanh 5V/GND ┘
                  │
                  ├──► MQ135 (VCC)
                  ├──► MOSFET 1 ──► Quạt          ◄── GPIO26
                  └──► MOSFET 2 ──► Đèn LED USB   ◄── GPIO25
```

| Chân ESP32 | Chữ in trên board | Nối tới |
|---|---|---|
| 3V3 | 3V3 | Thanh 3V3 |
| GND | GND | Thanh GND |
| GPIO4 | D4 | DATA của DHT11 |
| GPIO21 | D21 | SDA của OLED |
| GPIO22 | D22 | SCL của OLED |
| GPIO25 | D25 | PWM của MOSFET đèn |
| GPIO26 | D26 | PWM của MOSFET quạt |
| GPIO34 | D34 | Điểm giữa cầu phân áp của MQ135 |

Quy ước màu dây giúp dễ kiểm tra: **đỏ** 5 V, **cam** 3V3, **đen** GND, màu khác cho tín hiệu.

## Sơ đồ cắm dây trên breadboard

![Sơ đồ breadboard](docs/so-do-breadboard.png)

Bản phóng to: [so-do-breadboard.svg](docs/so-do-breadboard.svg). Số cột và chữ hàng là gợi ý, cắm cột khác cũng được miễn giữ đúng các điểm chung.

Loại dây: **C–C** (cái–cái) nối chân ESP32 với chân module, **Đ–C** (đực–cái) nối breadboard với chân ESP32 hoặc module, **Đ–Đ** (đực–đực) nối hai lỗ breadboard. Domino của jack DC và module MOSFET kẹp đầu dây bằng vít.

| # | Từ | Đến | Dây |
|---|---|---|---|
| 1 | Jack DC + | Thanh 5V, cột 3 | Đ, vặn vào domino |
| 2 | Jack DC − | Thanh GND trên, cột 6 | Đ, vặn vào domino |
| 3 | Tụ 1000 µF | + vào 5V cột 9, − vào GND trên cột 11 | Cắm trực tiếp |
| 4 | ESP32 GND | Thanh GND dưới, cột 2 | Đ–C |
| 5 | ESP32 3V3 | Thanh 3V3, cột 4 | Đ–C |
| 6 | GND trên, cột 62 | GND dưới, cột 62 | Đ–Đ |
| 7 | MQ135 VCC | Thanh 5V, cột 18 | Đ–C |
| 8 | MQ135 GND | GND trên, cột 20 | Đ–C |
| 9 | MQ135 AO | a24 | Đ–C |
| 10 | Điện trở 10 kΩ | b24 – b30 | Cắm trực tiếp |
| 11 | Điện trở 15 kΩ | c30 – c34 | Cắm trực tiếp |
| 12 | Tụ 100 nF (104) | e30 – e34 | Cắm trực tiếp |
| 13 | a34 | GND trên, cột 34 | Đ–Đ |
| 14 | ESP32 D34 | a30 (**đo điện áp trước**, xem bước 5) | Đ–C |
| 15 | ESP32 D4 | DHT11 DATA | C–C |
| 16 | DHT11 VCC / GND | 3V3 cột 43 / GND dưới cột 49 | Đ–C |
| 17 | ESP32 D22 / D21 | OLED SCL / SDA | C–C |
| 18 | OLED VCC / GND | 3V3 cột 23 / GND dưới cột 21 | Đ–C |
| 19 | ESP32 D26 | PWM của MOSFET quạt | Tùy chân module |
| 20 | MOSFET quạt GND, IN−, IN+ | GND trên cột 40, 44 / 5V cột 42 | Tùy chân module |
| 21 | ESP32 D25 | PWM của MOSFET đèn | Tùy chân module |
| 22 | MOSFET đèn GND, IN−, IN+ | GND trên cột 52, 56 / 5V cột 54 | Tùy chân module |
| 23 | MOSFET quạt OUT+ / OUT− | Dây đỏ / đen của quạt, kèm diode (vạch về OUT+) | Vặn domino |
| 24 | MOSFET đèn OUT+ / OUT− | VCC / GND của USB-A cái | Vặn domino |

Với module MOSFET, đầu tín hiệu thường là chân cắm hoặc lỗ hàn, đầu nguồn và tải là domino. Chân tín hiệu chưa hàn sẵn thì phải hàn.

## Bước 1 – Nguồn và breadboard

ESP32 để **ngoài** breadboard, nối bằng dây đực–cái. Breadboard chỉ làm thanh chia nguồn và gắn linh kiện nhỏ.

1. Chọn thanh nguồn phía trên làm **5V / GND**, thanh phía dưới làm **3V3 / GND**. Dán nhãn để không nhầm.
2. Nếu đường kẻ đỏ/xanh trên breadboard **đứt đoạn ở giữa**, cắm dây nối hai nửa của mỗi thanh.
3. Nối thanh GND trên với thanh GND dưới.
4. Cắm adapter vào jack DC cái. Vặn hai dây đực vào domino của jack: cực **+** và cực **−**.
5. **Trước khi cắm dây vào breadboard**, cắm điện và đo hai dây bằng đồng hồ (thang DC 20 V). Phải được khoảng **+4,8 đến +5,2 V**. Ra số âm là đảo cực.
6. Rút điện. Cắm dây + vào thanh 5V, dây − vào thanh GND.
7. Cắm **tụ 1000 µF** giữa thanh 5V và GND: chân dài vào 5V, chân có **vạch sọc** vào GND. Cắm ngược tụ có thể làm tụ phồng hoặc nổ.

**Đạt khi:** đo giữa hai thanh 5V và GND được khoảng 5 V.

## Bước 2 – ESP32, nạp thử

Chưa nối dây nào vào ESP32.

1. Cắm ESP32 vào máy tính bằng cáp USB.
2. Nạp chương trình:

   ```bash
   pio run -e esp32 -t upload
   ```

   Nếu dừng ở `Connecting...`, giữ nút **BOOT** đến khi bắt đầu nạp.
3. Mở Serial Monitor:

   ```bash
   pio device monitor -e esp32 --echo
   ```

   `--echo` giúp thấy chữ mình gõ. Thoát bằng `Ctrl + C`. Phải đóng monitor trước khi nạp lại.
4. Nhấn nút **EN** trên board.

**Đạt khi:** Serial hiện danh sách lệnh. Lúc này chưa có cảm biến nên có dòng `Khong tim thay OLED` và `T=-- (LOI)` là đúng. Chỉ số `G` nhảy lung tung cũng bình thường.

## Bước 3 – Màn hình OLED

Rút điện.

| OLED | Nối tới |
|---|---|
| VCC | Thanh **3V3** |
| GND | Thanh GND |
| SCL | D22 |
| SDA | D21 |

Nối thêm ESP32 `3V3` → thanh 3V3 và ESP32 `GND` → thanh GND.

**Đọc kỹ chữ trên màn hình**, vì có loại thứ tự là VCC–GND, có loại GND–VCC.

**Đạt khi:** cấp USB, OLED hiện `SMART BARN` và `Nhom 1` trong 2 giây, rồi chuyển sang màn số liệu. Nếu tối, xem [Xử lý lỗi](#xử-lý-lỗi).

## Bước 4 – Cảm biến DHT11

Rút điện.

**Loại module 3 chân:**

| DHT11 | Nối tới |
|---|---|
| VCC (hoặc +) | Thanh 3V3 |
| DATA (OUT, S) | D4 |
| GND (hoặc −) | Thanh GND |

**Loại trần 4 chân** (nhìn mặt lưới, đếm từ trái): chân 1 → 3V3, chân 2 → D4, chân 3 bỏ trống, chân 4 → GND. Cắm thêm **điện trở 10 kΩ giữa chân 1 và chân 2**.

**Đạt khi:** Serial hiện nhiệt độ gần với nhiệt độ phòng. Hà hơi nhẹ vào cảm biến thấy số thay đổi sau vài giây.

## Bước 5 – Cảm biến MQ135

Ngõ ra AO có thể lên tới 5 V, trong khi ESP32 chỉ chịu 3,3 V. **Bắt buộc có cầu phân áp.**

```
MQ135 AO ──[10kΩ]──┬──── D34
                   ├──[15kΩ]──── GND
                   └──[100nF]─── GND
```

Mã màu điện trở 4 vạch: **10 kΩ** là nâu–đen–cam, **15 kΩ** là nâu–xanh lá–cam. Nên đo lại bằng đồng hồ.

1. Rút điện.
2. Lắp trên breadboard, **chưa nối vào D34**: AO → điện trở 10 kΩ → một hàng trống (gọi là điểm giữa). Từ điểm giữa, cắm điện trở 15 kΩ và tụ 100 nF xuống GND.
3. Nối MQ135: VCC → thanh **5V**, GND → thanh GND, AO → đầu còn lại của điện trở 10 kΩ. Chân DO bỏ trống.
4. Cắm adapter và USB. Đo điểm giữa so với GND: **phải dưới 3,3 V** và bằng khoảng 0,6 lần điện áp tại AO.
5. Đo đạt rồi mới rút điện và nối điểm giữa vào **D34**.

**Đạt khi:** sau 2,5 phút, dòng `(dang lam nong)` biến mất và chỉ số `G` ổn định tương đối. Đưa một lượng nhỏ khí bật lửa (không đánh lửa) lại gần thì `G` tăng.

Cảm biến mới nên cấp điện liên tục khoảng 24 giờ trước khi hiệu chỉnh, vì giá trị còn trôi trong thời gian đầu.

## Bước 6 – Module MOSFET, quạt và đèn

Rút cả hai nguồn.

### 6.1. Nối module

| Chân module | Module quạt | Module đèn |
|---|---|---|
| PWM / TRIG | D26 | D25 |
| GND (cạnh PWM) | Thanh GND | Thanh GND |
| VIN+ / DC+ | Thanh 5V | Thanh 5V |
| VIN− / DC− | Thanh GND | Thanh GND |
| OUT+ / LOAD+ | Dây đỏ của quạt | VCC của module USB-A cái |
| OUT− / LOAD− | Dây đen của quạt | GND của module USB-A cái |

- Module USB-A cái chỉ nối **VCC và GND**, hai chân D−, D+ bỏ trống.
- Vặn chặt vít domino, giật nhẹ từng dây để thử.
- Không nhầm đầu **vào nguồn** với đầu **ra tải**.

### 6.2. Diode bảo vệ

Mắc **1N4007** song song với quạt, ngay tại domino ra tải: **đầu có vạch** về phía dây **đỏ** (OUT+), đầu kia về dây đen (OUT−). Cắm ngược diode sẽ gây ngắn mạch.

### 6.3. Thử tải

Cắm đèn LED vào cổng USB-A cái, cấp adapter rồi cấp USB, mở Serial Monitor và gõ lần lượt (Enter sau mỗi lệnh):

| Lệnh | Mong đợi |
|---|---|
| `manual` | Giữ nguyên công suất đang chạy |
| `den 0`, `quat 0` | Đèn và quạt tắt |
| `den 50` | Đèn sáng mờ |
| `den 100` | Đèn sáng hết |
| `quat 100` | Quạt quay mạnh |
| `quat 50` | Quạt quay chậm hơn |
| `quat 0` rồi `quat 50` | Quạt khởi động được từ trạng thái đứng yên |
| `auto` | Trở về điều khiển theo cảm biến |

Nếu quạt không quay hoặc kêu rít ở 50%, sửa trong [app_config.h](include/app_config.h) rồi nạp lại: tăng `FAN_KICKSTART_MS` (ví dụ 500), hoặc đổi `FAN_PWM_HZ` (thử 100, 500, 25000).

**Đạt khi:** cả hai tải chạy đủ 3 mức và ESP32 không khởi động lại khi quạt chạy.

## Bước 7 – Chạy toàn hệ thống

Gõ `auto`, đợi MQ135 làm nóng xong. DHT11 sai số khoảng ±2 °C và phản hồi chậm, nên **tăng giảm nhiệt từ từ**, đọc nhiệt độ trên OLED để đối chiếu.

| Nhiệt độ hiển thị | Đèn | Quạt |
|---|---|---|
| Dưới 28 | 100% | 0% |
| Từ 28 đến dưới 29 | 50% | 0% |
| Từ 29 đến 30 | 0% | 0% |
| Trên 30 đến 31 | 0% | 50% |
| Trên 31 | 0% | 100% |

| # | Thử | Mong đợi |
|---|---|---|
| 1 | Máy sấy để xa, thổi nhẹ vào DHT11 | Đèn 100 → 50 → tắt, quạt 50 → 100 |
| 2 | Để nguội dần | Thứ tự ngược lại |
| 3 | Khí bật lửa gần MQ135 | Vượt 1200 thì quạt 100%, dưới 1100 thì về theo nhiệt độ |
| 4 | Rút dây DATA của DHT11 (rút điện trước, rồi cấp lại) | Đèn tắt, OLED báo `LOI` |

Không thổi khí nóng sát cảm biến. Ghi kết quả vào mục 8.2 của [KE_HOACH.md](KE_HOACH.md).

## Bước 8 – Hiệu chỉnh ngưỡng khí

Ngưỡng 1100/1200 là theo đề tài. Số đo thực tế phụ thuộc cảm biến và cầu phân áp, nên cần đo lại.

1. Cấp điện cho MQ135 đủ lâu (khuyến nghị khoảng 24 giờ).
2. Ở không khí sạch, ghi chỉ số `G` trong 10–15 phút, lấy trung bình (giá trị nền).
3. Đưa nguồn khí thử lại gần, ghi giá trị đạt được.
4. Nếu giá trị nền khác xa 700, đặt lại trong [app_config.h](include/app_config.h). Gợi ý giữ khoảng cách như thiết kế:
   - `GAS_ON_THRESHOLD` = giá trị nền + 500
   - `GAS_OFF_THRESHOLD` = giá trị nền + 400
5. Nạp lại, thử lại tình huống 3 ở bước 7.

Ghi giá trị nền và ngưỡng mới vào báo cáo.

## Bước 9 – Kết nối Blynk

1. Làm theo [HUONG_DAN_BLYNK.md](HUONG_DAN_BLYNK.md) để có template, dashboard và token.
2. Điền vào `include/secrets.h`: 3 dòng `BLYNK_...`, và `WIFI_SSID`, `WIFI_PASSWORD` ở nhánh **`#else`**.
3. Wi-Fi phải là **2,4 GHz**.
4. Nạp lại và mở monitor:

   ```bash
   pio run -e esp32 -t upload
   pio device monitor -e esp32 --echo
   ```

**Đạt khi:** Serial hiện `Ready`, device trên Blynk là **Online**, số trên web khớp OLED. Khi đã dùng Blynk, nếu mất kết nối quá 60 giây lúc đang thủ công, thiết bị tự về tự động.

## Bước 10 – Chạy không cần máy tính

Chương trình đã lưu trong ESP32, chỉ cần cấp nguồn. Chọn **một** trong hai cách:

| Cách | Làm |
|---|---|
| Hai nguồn (đơn giản, an toàn) | Adapter cấp thanh 5V; ESP32 cắm USB vào một sạc điện thoại |
| Một nguồn | **Rút cáp USB**, nối thanh 5V → chân `VIN` của ESP32 |

Ở cách một nguồn, **phải tháo dây VIN trước khi cắm USB** vào máy tính.

## Bước 11 – Gắn lên mô hình chuồng

- Đặt DHT11 và MQ135 trong chuồng, **cách xa đèn** để đèn không làm sai số đo.
- Tránh để quạt thổi thẳng vào MQ135.
- Quạt gắn trên vách để hút khí ra ngoài.
- ESP32, breadboard và module MOSFET đặt ngoài chuồng.
- Cố định dây bằng băng keo hoặc dây rút, kiểm tra lại sau khi di chuyển.
- Chạy thử liên tục 2 giờ trước ngày demo, chuẩn bị điểm phát Wi-Fi từ điện thoại.

## Xử lý lỗi

| Hiện tượng | Nguyên nhân có thể | Cách xử lý |
|---|---|---|
| Máy không thấy cổng nạp | Cáp chỉ sạc, thiếu driver | Đổi cáp, cài driver CP2102 / CH340 |
| Dừng ở `Connecting...` | Board không tự vào chế độ nạp | Giữ nút **BOOT** |
| Cổng đang bận khi nạp | Serial Monitor còn mở | Đóng monitor |
| Chữ rác trên Serial | Sai tốc độ | Dùng 115200 |
| `Khong tim thay OLED` | Sai dây, sai địa chỉ | Kiểm tra SDA/SCL; đổi `OLED_ADDRESS` thành `0x3D` |
| Nhiệt độ luôn `LOI` | Sai chân DATA, thiếu điện trở kéo lên, nạp nhầm bản `wokwi` | Kiểm tra dây, nạp bản `esp32` |
| `G` luôn gần 0 | AO chưa nối, MQ135 chưa có 5 V | Đo AO và điểm giữa cầu phân áp |
| `G` luôn 4095 | Điện áp quá cao hoặc thiếu điện trở 15 kΩ | **Rút D34 ngay**, đo lại cầu phân áp |
| Quạt hoặc đèn không chạy | Thiếu GND chung, sai đầu vào/ra | Đo 5 V tại đầu vào module |
| Tải chạy hết công suất dù đặt 0 | Sai chân PWM hoặc module lỗi | Kiểm tra D25/D26, thử đổi module |
| Đèn không đổi độ sáng đúng | Đèn có mạch điều khiển bên trong | Dùng đèn LED đơn giản, không nút cảm ứng |
| ESP32 khởi động lại, báo `Brownout detector` | Sụt áp | Dùng adapter 2 A, kiểm tra tụ, diode, dây GND; không lấy 5 V cho tải từ ESP32 |
