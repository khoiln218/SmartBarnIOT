#include <Arduino.h>

#include "Actuators.h"
#include "Cloud.h"
#include "Control.h"
#include "Display.h"
#include "Sensors.h"
#include "app_config.h"

namespace {

control::Controller controller({config::TEMP_HYSTERESIS,
                                config::GAS_ON_THRESHOLD,
                                config::GAS_OFF_THRESHOLD,
                                config::MANUAL_OFFLINE_TIMEOUT_MS});

uint32_t lastDisplayMs = 0;
uint32_t lastLogCheckMs = 0;
uint32_t lastSendMs = 0;

// Một dòng trạng thái, chỉ in khi có thay đổi hoặc đến chu kỳ nhắc lại.
// Dùng \r\n vì terminal của Wokwi không tự về đầu dòng khi gặp \n.
void logStatus(uint32_t now, const control::Inputs& in,
               const control::Output& out, bool manual, bool polluted) {
  static String lastState;
  static int lastGas = 0;
  static uint32_t lastPrintMs = 0;

  char temp[16];
  if (in.tempValid) {
    snprintf(temp, sizeof(temp), "T=%.1f", in.temperature);
  } else {
    snprintf(temp, sizeof(temp), "T=-- (LOI)");
  }

  char state[64];
  snprintf(state, sizeof(state), "%d %s %d %u %u %d", manual, temp,
           in.gasValid, out.heater, out.fan, polluted);

  const bool changed =
      lastState != state || abs(in.gas - lastGas) >= config::LOG_GAS_STEP;
  if (!changed && now - lastPrintMs < config::LOG_HEARTBEAT_MS) return;
  lastState = state;
  lastGas = in.gas;
  lastPrintMs = now;

  Serial.printf("%5lus %-10s %s G=%d%s | den=%u quat=%u%s\r\n",
                static_cast<unsigned long>(now / 1000),
                manual ? "[THU CONG]" : "[TU DONG]", temp, in.gas,
                in.gasValid ? "" : " (dang lam nong)", out.heater, out.fan,
                polluted ? " | O NHIEM" : "");
}

void printHelp() {
  Serial.println("Lenh: auto | manual | den 0|50|100 | quat 0|50|100");
  Serial.println("      net off|on | dht off|on | help");
}

// Lệnh qua Serial Monitor, dùng khi thử nghiệm không có Blynk
void runCommand(String command) {
  command.trim();
  command.toLowerCase();
  if (command.length() == 0) return;

  if (command == "auto") {
    controller.setMode(control::Mode::Auto);
  } else if (command == "manual") {
    controller.setMode(control::Mode::Manual);
  } else if (command.startsWith("den ") || command.startsWith("quat ")) {
    const control::Device device = command.startsWith("den ")
                                       ? control::Device::Heater
                                       : control::Device::Fan;
    const String value = command.substring(command.indexOf(' ') + 1);
    if (value != "0" && value != "50" && value != "100") {
      printHelp();
      return;
    }
    if (controller.mode() != control::Mode::Manual) {
      Serial.println("Hay go 'manual' truoc");
      return;
    }
    const uint8_t level = value.toInt();
    if (level == 0) {
      controller.setSwitch(device, 50, false);
      controller.setSwitch(device, 100, false);
    } else {
      controller.setSwitch(device, level, true);
    }
  } else if (command == "net off" || command == "net on") {
    cloud::setForcedOffline(command == "net off");
  } else if (command == "dht off" || command == "dht on") {
    sensors::setDhtFault(command == "dht off");
  } else {
    printHelp();
    return;
  }
  Serial.println("OK: " + command);
}

void readSerial() {
  static String buffer;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      runCommand(buffer);
      buffer = "";
    } else if (buffer.length() < 32) {
      buffer += c;
    }
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  actuators::begin();  // tắt tải ngay khi khởi động
  display::begin();
  sensors::begin();
  cloud::begin(controller);
  printHelp();
}

void loop() {
  readSerial();
  cloud::update(millis());

  const uint32_t now = millis();
  sensors::update(now);

  const control::Inputs inputs = {sensors::temperatureValid(),
                                  sensors::temperature(),
                                  sensors::gasValid(now), sensors::gas()};
  controller.update(inputs);

  // Quy tắc mất kết nối chỉ áp dụng khi có dùng Blynk hoặc đang giả lập
  const bool offline =
      cloud::forcedOffline() || (cloud::enabled() && !cloud::connected());
  if (controller.checkOffline(now, offline)) {
    Serial.println("Mat ket noi qua lau, ve che do tu dong");
  }

  const control::Output out = controller.output();
  const bool manual = controller.mode() == control::Mode::Manual;
  actuators::apply(out.heater, out.fan, now);
  cloud::publishState();

  if (now >= config::SPLASH_MS &&
      now - lastDisplayMs >= config::DISPLAY_INTERVAL_MS) {
    lastDisplayMs = now;
    display::show({inputs.tempValid, inputs.temperature, inputs.gasValid,
                   inputs.gas, manual, controller.polluted(), out.heater,
                   out.fan});
  }

  if (now - lastSendMs >= config::CLOUD_SEND_INTERVAL_MS) {
    lastSendMs = now;
    cloud::sendSensors(inputs.tempValid, inputs.temperature, inputs.gasValid,
                       inputs.gas);
  }

  // Chờ DHT đọc lần đầu để không báo lỗi giả lúc khởi động
  if (now >= config::DHT_INTERVAL_MS + config::LOG_CHECK_MS &&
      now - lastLogCheckMs >= config::LOG_CHECK_MS) {
    lastLogCheckMs = now;
    logStatus(now, inputs, out, manual, controller.polluted());
  }

  delay(10);  // nhường CPU, giúp mô phỏng chạy nhẹ hơn
}
