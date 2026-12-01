#pragma once
#include <stdint.h>

namespace config {

// ----- Chân kết nối -----
constexpr uint8_t PIN_DHT = 4;
constexpr uint8_t PIN_GAS = 34;  // ADC1
constexpr uint8_t PIN_HEATER = 25;
constexpr uint8_t PIN_FAN = 26;
constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;
constexpr uint8_t OLED_ADDRESS = 0x3C;  // một số màn dùng 0x3D
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;

// ----- Ngưỡng điều khiển -----
constexpr float TEMP_HYSTERESIS = 0.0f;  // °C
constexpr int GAS_ON_THRESHOLD = 1200;   // bật quạt khi > ngưỡng này
constexpr int GAS_OFF_THRESHOLD = 1100;  // tắt quạt khi < ngưỡng này

// ----- PWM -----
constexpr uint8_t PWM_RESOLUTION_BITS = 8;
constexpr uint8_t HEATER_CHANNEL = 0;  // kênh 0 và 2 dùng hai timer khác nhau
constexpr uint8_t FAN_CHANNEL = 2;
constexpr uint32_t HEATER_PWM_HZ = 1000;
constexpr uint32_t FAN_PWM_HZ = 1000;
constexpr uint32_t FAN_KICKSTART_MS = 300;

// ----- Chu kỳ (ms) -----
constexpr uint32_t DHT_INTERVAL_MS = 2000;
constexpr uint32_t GAS_INTERVAL_MS = 500;
constexpr uint32_t DISPLAY_INTERVAL_MS = 500;
constexpr uint32_t SPLASH_MS = 2000;  // giữ màn hình tên nhóm lúc khởi động
constexpr uint32_t LOG_CHECK_MS = 500;       // ghi log ngay khi có thay đổi
constexpr uint32_t LOG_HEARTBEAT_MS = 10000;  // không đổi thì nhắc lại
constexpr int LOG_GAS_STEP = 30;  // dao động khí nhỏ hơn mức này không ghi log
constexpr uint32_t CLOUD_SEND_INTERVAL_MS = 10000;
constexpr uint32_t CLOUD_RETRY_INTERVAL_MS = 30000;
constexpr uint32_t CLOUD_CONNECT_TIMEOUT_MS = 3000;
constexpr uint32_t MANUAL_OFFLINE_TIMEOUT_MS = 60000;

// ----- Cảm biến -----
constexpr uint8_t DHT_MAX_FAILURES = 3;
constexpr uint8_t GAS_SAMPLES = 20;

#ifdef SIMULATION
constexpr uint32_t GAS_WARMUP_MS = 5000;  // rút ngắn khi mô phỏng
#else
constexpr uint32_t GAS_WARMUP_MS = 150000;  // 2,5 phút
#endif

}  // namespace config
