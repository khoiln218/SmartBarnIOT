#include "Cloud.h"

// secrets.h phải đứng trước thư viện Blynk
#include "secrets.h"
#define BLYNK_PRINT Serial
#include <BlynkSimpleEsp32.h>
#include <WiFi.h>

#include "app_config.h"

namespace cloud {
namespace {

control::Controller* ctrl = nullptr;
bool offlineForced = false;
bool attempted = false;
uint32_t lastAttemptMs = 0;
uint32_t connectedAtMs = 0;

// Giá trị đã gửi lần trước, -1 là cần gửi lại
int sentMode = -1;
int sentSwitch[4] = {-1, -1, -1, -1};
String sentStatus;

void invalidate() {
  sentMode = -1;
  for (int& value : sentSwitch) value = -1;
  sentStatus = "";
}

const char* describe(control::TempState state) {
  switch (state) {
    case control::TempState::Cold:
      return "Lạnh";
    case control::TempState::Cool:
      return "Hơi lạnh";
    case control::TempState::Optimal:
      return "Tối ưu";
    case control::TempState::Warm:
      return "Hơi nóng";
    case control::TempState::Hot:
      return "Nóng";
    default:
      return "Lỗi cảm biến nhiệt";
  }
}

void onSwitch(control::Device device, uint8_t level, bool on, int index) {
  ctrl->setSwitch(device, level, on);
  sentSwitch[index] = -1;  // trả công tắc về đúng trạng thái thực
}

}  // namespace

bool enabled() { return strlen(BLYNK_AUTH_TOKEN) > 0; }

bool connected() { return enabled() && !offlineForced && Blynk.connected(); }

bool forcedOffline() { return offlineForced; }

void begin(control::Controller& controller) {
  ctrl = &controller;
  if (!enabled()) {
    Serial.println("[cloud] Chua co token Blynk, chay doc lap");
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL);
  Blynk.config(BLYNK_AUTH_TOKEN);
}

void update(uint32_t nowMs) {
  // Không gọi Blynk khi chưa có Wi-Fi để vòng lặp không bị chặn
  if (!enabled() || offlineForced || WiFi.status() != WL_CONNECTED) return;

  if (Blynk.connected()) {
    Blynk.run();
  } else if (!attempted ||
             nowMs - lastAttemptMs >= config::CLOUD_RETRY_INTERVAL_MS) {
    attempted = true;
    lastAttemptMs = nowMs;
    Blynk.connect(config::CLOUD_CONNECT_TIMEOUT_MS);
  }
}

void setForcedOffline(bool offline) {
  if (offline == offlineForced) return;
  offlineForced = offline;
  if (!enabled()) return;
  if (offline) {
    Blynk.disconnect();
  } else {
    attempted = false;  // kết nối lại ngay
  }
}

void sendSensors(bool tempValid, float temperature, bool gasValid, int gas) {
  if (!connected()) return;
  if (tempValid) Blynk.virtualWrite(V0, temperature);
  if (gasValid) Blynk.virtualWrite(V1, gas);
}

void publishState() {
  if (!connected()) return;
  // Chờ Blynk.syncVirtual() trả về xong rồi mới ghi đè
  if (millis() - connectedAtMs < 2000) return;

  const control::Output out = ctrl->output();
  const int mode = ctrl->mode() == control::Mode::Manual ? 1 : 0;
  if (mode != sentMode) {
    Blynk.virtualWrite(V2, mode);
    sentMode = mode;
  }

  const int values[4] = {out.fan == 50, out.fan == 100, out.heater == 50,
                         out.heater == 100};
  const int pins[4] = {V3, V4, V5, V6};
  for (int i = 0; i < 4; i++) {
    if (values[i] != sentSwitch[i]) {
      Blynk.virtualWrite(pins[i], values[i]);
      sentSwitch[i] = values[i];
    }
  }

  String status = describe(ctrl->tempState());
  if (ctrl->polluted()) status += " - Khí ô nhiễm";
  status += " | Đèn " + String(out.heater) + "% - Quạt " + String(out.fan) + "%";
  if (status != sentStatus) {
    Blynk.virtualWrite(V7, status);
    sentStatus = status;
  }
}

}  // namespace cloud

BLYNK_CONNECTED() {
  cloud::connectedAtMs = millis();
  cloud::invalidate();
  Blynk.syncVirtual(V2, V3, V4, V5, V6);
}

BLYNK_WRITE(V2) {
  cloud::ctrl->setMode(param.asInt() ? control::Mode::Manual
                                     : control::Mode::Auto);
  cloud::sentMode = -1;
}

BLYNK_WRITE(V3) {
  cloud::onSwitch(control::Device::Fan, 50, param.asInt(), 0);
}

BLYNK_WRITE(V4) {
  cloud::onSwitch(control::Device::Fan, 100, param.asInt(), 1);
}

BLYNK_WRITE(V5) {
  cloud::onSwitch(control::Device::Heater, 50, param.asInt(), 2);
}

BLYNK_WRITE(V6) {
  cloud::onSwitch(control::Device::Heater, 100, param.asInt(), 3);
}
